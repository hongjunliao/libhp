/*!
 * This file is PART of libhp project
 * @author hongjun.liao <docici@126.com>, @date 2026/12/30
 *
 * HD wallet,Descriptors
 * */

/////////////////////////////////////////////////////////////////////////////////////////

#include "hp_config.h"
#ifdef LIBHP_WITH_SECP256K1
#include "hp/btc/hp_wallet.h"
// #include <cstdio>
// #include <cstring>
// #include <cassert>
// #include <utility>
// #include <cstdlib>
// #include "lhj_boss.h"
// #include "crypto/hex_base.h"
// #include "crypto/sha256.h"
// #include <crypto/common.h>
//
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// /* 将单个十六进制字符转为数值，失败返回 -1 */
// static int hex_val(char c) {
//     if (c >= '0' && c <= '9') return c - '0';
//     if (c >= 'a' && c <= 'f') return c - 'a' + 10;
//     if (c >= 'A' && c <= 'F') return c - 'A' + 10;
//     return -1;
// }
//
// uint8_t * lhj_txid_from(uint8_t const txidhex[64], uint8_t txid[32])
// {
// 	for (int i = 0; i < 32; i++) {
//         int hi = hex_val(txidhex[2 * i]);
//         int lo = hex_val(txidhex[2 * i + 1]);
//         if (hi < 0 || lo < 0)
//             return txid;
//         txid[31 - i] = (uint8_t)((hi << 4) | lo);
//     }
// 	return txid;
// }
//
// uint8_t * lhj_txid_to(const uint8_t txid[32], uint8_t txidhex[65])
// {
//     static const char hx[] = "0123456789abcdef";
//     if (!txid || !txidhex) return NULL;
//
//     for (int i = 0; i < 32; i++) {
//         uint8_t b = txid[31 - i];          /* 反转字节序 */
//         txidhex[i * 2]     = hx[b >> 4];
//         txidhex[i * 2 + 1] = hx[b & 0x0f];
//     }
// 	txidhex[64] = '\0';
//     return txidhex;
// }
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// // serialization
//
// // 什么是compactsize/varint?
// // 指序列化时,对整型数i字进行变长编码的格式;例如,如果i < 253, 那么只需要一个字节即可存储,但>USHRT_MAX时,显然一个字节不够
// // 参见:bitcoin/src/serialize.h
// /**
//  * Compact Size
//  * size <  253        -- 1 byte
//  * size <= USHRT_MAX  -- 3 bytes  (253 + 2 bytes)
//  * size <= UINT_MAX   -- 5 bytes  (254 + 4 bytes)
//  * size >  UINT_MAX   -- 9 bytes  (255 + 8 bytes)
//  */
// static constexpr inline unsigned int compactsz(uint64_t nSize)
// {
//     if (nSize < 253)             	return sizeof(unsigned char);
//     else if (nSize <= 0xffff) 		return 3;
//     else if (nSize <= 0xffffffffULL) return 5;
//     else                         	return 9;
// }
//
// size_t encode_compact_size(size_t n, uint8_t *out) {
// 	if (n < 253) {
// 		out[0] = (uint8_t)n;
// 		return 1;
// 	} else if (n <= 0xffff) {
// 		out[0] = 253;
// 		out[1] = (uint8_t)(n & 0xff);
// 		out[2] = (uint8_t)((n >> 8) & 0xff);
// 		return 3;
// 	} else {
// 		out[0] = 254;
// 		out[1] = (uint8_t)(n & 0xff);
// 		out[2] = (uint8_t)((n >> 8) & 0xff);
// 		out[3] = (uint8_t)((n >> 16) & 0xff);
// 		out[4] = (uint8_t)((n >> 24) & 0xff);
// 		return 5;
// 	}
// 	//FIXME: n <= 0xffffffffULL
// }
//
// #define append(p, d, n, i, M) do{ if(i + n <= M) memcpy(p + i, d, n); i += n; }while(0)
// #define append_le(N, p, le, i, M) do{ if(i + (N)/8 <= M) WriteLE##N(p + i, le); i += (N)/8; }while(0)
// #define append_varint(p, varint, i, M) do { if(i + compactsz(varint) <= M) encode_compact_size(varint, p + i); \
// 												i += compactsz(varint);}while(0)
//
// // # Given arrays of inputs and outputs (no witnesses!) compute the txid.
// // # Return the 32 byte txid as a *reversed* hex-encoded string.
// // # https://developer.bitcoin.org/reference/transactions.html#raw-transaction-format
// // def get_txid(inputs: List[bytes], outputs: List[bytes]) -> str:
// /*
//  * 计算交易 txid（无 witness）
//  *
//  * 参数：
//  *   inputs:        已序列化的输入数组（每个元素是完整 TxIn 字节）
//  *   input_lens:    每个输入的长度
//  *   n_inputs:      输入个数
//  *   outputs:       已序列化的输出数组（每个元素是完整 CTxOut 字节）
//  *   output_lens:   每个输出的长度
//  *   n_outputs:     输出个数
//  *
//  */
// uint8_t * lhj_get_txid(uint8_t txid[32], const uint8_t *const *inputs, const size_t *input_lens, size_t n_in,
//                             const uint8_t *const *outputs, const size_t *output_lens, size_t n_out)
// {
// 	uint8_t * buf = 0;
// 	size_t len = 512, pos = 0;
// 	for(;;){
// 		buf = buf? (uint8_t *)realloc(buf, len): (uint8_t *)malloc(len);
// 		/* nVersion = 4 (LE) */
// 		append_le(32, buf, 2, pos, len);
// 		/* 输入个数 + 输入 */
// 		append_varint(buf, n_in, pos, len);
// 		for (size_t i = 0; i < n_in; i++) {
// 			append(buf, inputs[i], input_lens[i], pos, len);
// 		}
// 		/* 输出个数 + 输出 */
// 		append_varint(buf, n_out, pos, len);
// 		for (size_t i = 0; i < n_out; i++) {
// 			append(buf, outputs[i], output_lens[i], pos, len);
// 		}
// 		/* nLockTime = 0 (LE) */
// 		append_le(32, buf, 0, pos, len);
//
// 		if(pos < len) break;
//
// 		len = pos;
// 		pos = 0;
// 	}
//
// 	uint8_t h[32];
// 	CSHA256().Write(buf, pos).Finalize(h);
// 	CSHA256().Write(h, 32).Finalize(txid);
//
// 	free(buf);
// 	return txid;
// }
//
// size_t lhj_prefixbuf(uint8_t * out, size_t outlen, uint8_t const * buf, size_t buflen, char mode)
// {
// 	size_t pos = 0;
// 	if(mode == 0){
// 		append_varint(out, buflen, pos, outlen);
// 		append(out, buf, buflen, pos, outlen);
// 	}
// 	return pos;
// }
// // # Given arrays of inputs, outputs, and witnesses, assemble the complete
// // # transaction and serialize it for broadcast. Return bytes as hex-encoded string
// // # suitable to broadcast with Bitcoin Core RPC.
// // # https://en.bitcoin.it/wiki/Protocol_documentation#tx
// // def assemble_transaction(inputs: List[bytes], outputs: List[bytes], witnesses: List[bytes]) -> str:
//
// // 这个函数把 inputs、outputs、witnesses 组装成完整的比特币交易并序列化，最终返回十六进制字符串。
// // 交易序列化格式（BIP 144 带 witness）
// // nVersion          4 字节 LE
// // [flag]            2 字节 0x00 0x01   ← 仅当有 witness 时存在
// // tx_in_count       varint
// // tx_in[]           每个: outpoint(36) || scriptSig(len+bytes) || sequence(4)
// // tx_out_count      varint
// // tx_out[]          每个: value(8) || scriptPubKey(len+bytes)
// // tx_witness[]      每个: varint(item_count) || (varint(len) || item)*   ← 仅当有 witness
// // nLockTime         4 字节 LE
// /*
//  * 组装并序列化交易，返回十六进制字符串
//  * hex_out 需至少 (序列化字节数 * 2 + 1) 字节。
//  *
//  * @param inputs[i]:    已序列化的 TxIn（outpoint 36 + varint(scriptSig_len) + scriptSig + sequence 4）
//  * @param outputs[i]:   已序列化的 TxOut（value 8 + varint(scriptPubKey_len) + scriptPubKey）
//  * @param witnesses[i]: 已序列化的 witness 段（varint(item_count) + items）
//  *               若某个输入无 witness，传 NULL，长度 0
//  * @return： 交易实际大小
//  */
//
// size_t assemble_transaction(uint8_t *txout, size_t txoutlen,
//                             const uint8_t *const *inputs, const size_t *input_lens, size_t n_in,
//                             const uint8_t *const *outputs, const size_t *output_lens, size_t n_out,
//                             const uint8_t *const *witnesses, const size_t *witness_lens)
// {
// 	int has_witness = 0;
// 	for (size_t i = 0; i < n_in; i++)
// 		if (witnesses && witnesses[i] && witness_lens[i] > 0) { has_witness = 1; break; }
// 	/* nVersion = 4 (LE) */
// 	size_t pos = 0;
// 	append_le(32, txout, 2, pos, txoutlen);
// 	/* 有 witness 时插入 flag 0x00 0x01 */
//     if (has_witness) {
//         uint8_t flag[2] = {0x00, 0x01};
//         append(txout, flag, 2, pos, txoutlen);
//     }
// 	/* 输入个数 + 输入 */
//     append_varint(txout, n_in, pos, txoutlen);
//     for (size_t i = 0; i < n_in; i++) {
//         append(txout, inputs[i], input_lens[i], pos, txoutlen);
//     }
// 	/* 输出个数 + 输出 */
//     append_varint(txout, n_out, pos, txoutlen);
//     for (size_t i = 0; i < n_out; i++) {
//         append(txout, outputs[i], output_lens[i], pos, txoutlen);
//     }
//     /* witness 段（仅当有 witness） */
//     if (has_witness) {
//         for (size_t i = 0; i < n_in; i++) {
//             if (witnesses && witnesses[i] && witness_lens[i] > 0) {
//         		append(txout, witnesses[i], witness_lens[i], pos, txoutlen);
//             } else {
//                 /* 该输入无 witness：写 0 个栈元素 */
//     			append_varint(txout, 0, pos, txoutlen);
//             }
//         }
//     }
// 	/* nLockTime = 0 (LE) */
// 	append_le(32, txout, 0, pos, txoutlen);
//
// 	return pos;
// }
//
// #include "base58.h"
// #include <algorithm>
// #include <arpa/inet.h> //nhtonl
// #include <cassert>
// #include <stdio.h>
// #include <string.h>
// /* ---------- 简单的 Base58Check 解码（用于 xprv 解码） ---------- */
// static const char *BASE58_ALPHABET = "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";
//
// static int base58_encode(int n, uint8_t * out)
// {
// 	int i = 0;
// 	for(; n > 0; i++) {
// 		out[i] = BASE58_ALPHABET[n % 58];
// 		n /= 58;
// 	}
// 	std::reverse(out, out + i);
// 	return 0;
// }
//
// static int base58_decode(const char *in, int *out)
// {
// 	int n = 0;
// 	for (size_t i = 0; i < strlen(in); ++i)
// 	{
// 		const char *p = strchr(BASE58_ALPHABET, in[i]);
// 		if (!p)
// 		{
// 			return -1;
// 		}
// 		int carry = (int)(p - BASE58_ALPHABET);
// 		n = n * 58 + carry;
// 	}
// 	*out = n;
// 	return 0;
// }
//
// int boss_base58_decode(const char *in, uint8_t *out, int max_ret_len) {
// 	const std::string str{in};
// 	std::vector<uint8_t> vchRet;
// 	auto r = DecodeBase58(str, vchRet, max_ret_len);
// 	if (!r) {
// 		return -1;
// 	}
// 	// std::copy(vchRet.begin(), vchRet.end(), out);
// 	memcpy(out, vchRet.data(), vchRet.size());
// 	return 0;
// }
//
// int boss_base58_main(int argc, char **argv)
// {
// 	int rc = 0;
// 	uint8_t out[128] = "";
// 	base58_encode(123456789, out);
// 	assert(strcmp((char const *)out, "BukQL") == 0);
// 	int n = 0;
// 	base58_decode("BukQL", &n);
// 	assert(n == 123456789);
//
// 	boss_base58_decode("BukQL", out, 128);
// 	n = 0;
// 	memcpy(&n, out, sizeof(int));
// 	assert(n == ntohl(123456789));
// 	return 0;
// }
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// #include <iostream>
// #include <stdio.h>
// #include <stdlib.h>
// #include <string.h>
// #include <stdint.h>
// #include <inttypes.h>
// #include <ctype.h>
// #include <errno.h>
// #include <math.h>
// #include <cassert>
// #include <string>
// #include <set>
//
// #include <secp256k1.h>
// #include <secp256k1_extrakeys.h>
// #include <secp256k1_schnorrsig.h>
//
// #include "crypto/hmac_sha512.h" //CHMAC_SHA512
// #include <crypto/sha256.h>
//
// #include <univalue.h>
// #include <crypto/hex_base.h>
// #include <utility>
// #include "lhj_boss.h"
// #include "spend.h"
//
// extern spend_opt g_opt;
// extern lhj_wallet g_wallet;
// /* ---------- 常量与配置 ---------- */
// static const uint32_t HARDENED_OFFSET = 0x80000000u;
//
// /* ---------- 简单的 Base58Check 解码（用于 xprv 解码） ---------- */
// static const char *BASE58_ALPHABET = "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz";
//
// // #Decode a base58 string into an array of bytes
// // def base58_decode(base58_string : str)->bytes : base58_alphabet =
// //     "123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz"
// // #Convert Base58 string to a big integer
//
// // #Convert the integer to bytes
//
// // #Chop off the 32 checksum bits and return
// // #BONUS POINTS : Verify the checksum !
// int boss_base58_decode(const char *in, uint8_t *out, int max_ret_len);
//
// // #Deserialize the extended key bytes and return a JSON object
// // #https: // github.com/bitcoin/bips/blob/master/bip-0032.mediawiki#serialization-format
// // # 4 byte : version bytes(mainnet : 0x0488B21E public, 0x0488ADE4 private;      \
// //                          testnet : 0x043587CF public, 0x04358394 private)
// // # 1 byte : depth : 0x00 for master nodes, 0x01 for level - 1 derived keys, ....
// // # 4 bytes : the fingerprint of the parent's key (0x00000000 if master key)
// // # 4 bytes : child number.This is ser32(                                        \
// //     i) for i in xi = xpar / i,                                                 \
// //                 with xi the key being serialized.(0x00000000 if master key)
// // # 32 bytes : the chain code
// // # 33 bytes : the public key or private key data(serP(                          \
// //     K) for public keys, 0x00 || ser256(k) for private keys)
//
// int boss_deserialize_key(uint8_t *k, lhj_extkey& extk) {
//
//     extk.nDepth = k[0];
//     memcpy(extk.fingerprint, k + 1, 4);
//     memcpy(&extk.nChild, k + 5, 4);
//     memcpy(extk.chaincode, k + 9, 32);
//     assert(k[41] == 0x00); /* private key */
//     memcpy(extk.key, k + 42, 32);
//     return 0;
// }
//
// // #Compute a tagged hash as defined in
// // #https: // github.com/bitcoin/bips/blob/master/bip-0340.mediawiki#design
// int tagged_hash(const uint8_t *data, size_t data_len, const char *tag, size_t tag_len, uint8_t *output)
// {
//     // Implementation for tagged hash
//     // CSHA256().Write((const uint8_t*)tag, tag_len).Finalize(taghash);
//   if (!secp256k1_tagged_sha256(secp256k1_context_static, output, (const uint8_t *)tag, tag_len, data, data_len)) {
//     return -4;
//   }
//     return 0;
// }
//
// // # Perform a BIP32 parent private key -> child private key operation
// // # Return a JSON object with "key" and "chaincode" properties as bytes
// // # https://github.com/bitcoin/bips/blob/master/bip-0032.mediawiki#user-content-Private_parent_key_rarr_private_child_key
// // def derive_priv_child(key: PrivateKey, chaincode: bytes, index: int, hardened: bool) -> object:
// int derive_priv_child(const uint8_t parent_priv32[32],
//                     const uint8_t parent_chaincode[32],
//                     uint32_t index,
//                     uint8_t child_priv32[32],
//                     uint8_t child_chaincode[32],
//                     secp256k1_context *ctx)
// {
//     if (parent_priv32 == nullptr || parent_chaincode == nullptr ||
//         child_priv32 == nullptr || child_chaincode == nullptr || ctx == nullptr) {
//         return -1;
//     }
//
//     uint8_t data[37];
//     size_t data_len;
//     if ((index & HARDENED_OFFSET) != 0) {
//         data[0] = 0;
//         memcpy(data + 1, parent_priv32, 32);
//         data_len = 33;
//     } else {
//         secp256k1_pubkey pubkey;
//         if (!secp256k1_ec_pubkey_create(ctx, &pubkey, parent_priv32)) {
//             return -1;
//         }
//         size_t pubkey_len = 33;
//         if (!secp256k1_ec_pubkey_serialize(ctx, data, &pubkey_len,
//                                            &pubkey, SECP256K1_EC_COMPRESSED) ||
//             pubkey_len != 33) {
//             return -1;
//         }
//         data_len = 33;
//     }
//
//     data[data_len++] = static_cast<uint8_t>((index >> 24) & 0xff);
//     data[data_len++] = static_cast<uint8_t>((index >> 16) & 0xff);
//     data[data_len++] = static_cast<uint8_t>((index >> 8) & 0xff);
//     data[data_len++] = static_cast<uint8_t>(index & 0xff);
//
//     uint8_t i512[CHMAC_SHA512::OUTPUT_SIZE];
//     CHMAC_SHA512(parent_chaincode, 32).Write(data, data_len).Finalize(i512);
//
//     memcpy(child_priv32, parent_priv32, 32);
//     if (!secp256k1_ec_seckey_tweak_add(ctx, child_priv32, i512)) {
//         return -1;
//     }
//     memcpy(child_chaincode, i512 + 32, 32);
//     return 0;
// }
//
// // parse path: "/86h/1h/0h/0/*"
// static int parse_desc_path( const char * path, size_t len, uint32_t *paths, size_t *path_len) {
//     assert(path && len > 1 && paths && path_len);
//
//     *path_len = 0;
//     for(auto b = path + 1, e = strchr(b, '/');;){
//         if (!(b && e)) return 0;
//         if(!(e - b > 0)) return -1;
//
//         auto index = (char *)malloc(e - b + 1);
//         strncpy(index, b, e - b);
//         paths[*path_len] = (uint32_t)strtol(index, 0, 10);
//         if(b[e - b - 1] == 'h')
//             paths[*path_len] |= HARDENED_OFFSET;
//         ++*path_len;
//         free(index);
//
//         b = e + 1;
//         e = strchr(b, '/');
//     }
//     return 0;
// }
//
// // # Given a master secp256k1 PrivateKey object, a chaincode as bytes, and a BIP32 derivation path,
// // # compute the first 2000 child private keys.
// // # Return an array of keys encoded as secp256k1 PrivateKey objects.
// // # The derivation path is formatted as an array of (index: int, hardened: bool) tuples.
// // def get_wallet_privs(key: PrivateKey, chaincode: bytes, path: List[Tuple[int, bool]]) -> List[PrivateKey]:
// //     out = []
// //     # Derive the account key from the path
// //
// //     return out
// // static  int get_wallet_privs() {
//
// // }
// /* 将私钥对应的 xonly pubkey tweak 得到 output pubkey（xonly） */
// /* 输入: priv32 (32), ctx 已初始化
//    输出: out_xonly (32), 若返回非0表示成功
// */
//
// int derive_taproot_output_xonly(const uint8_t priv32[32],
//                      const uint8_t * taptree_root, uint8_t *out_xonly32, int * pk_parity,
//                      secp256k1_context *ctx)
//                      {
//   secp256k1_keypair keypair;
//   /* 创建 keypair（私钥 -> keypair） */
//   if (!secp256k1_keypair_create(ctx, &keypair, priv32)) {
//     return -1;
//   }
//
//   /* 提取 internal x-only pubkey */
//   secp256k1_xonly_pubkey internal_xonly;
//   if (!secp256k1_keypair_xonly_pub(ctx, &internal_xonly, 0,
//                                    &keypair)) {
//     return -2;
//   }
//
//   uint8_t msg[32 + 32];
//   if (!secp256k1_xonly_pubkey_serialize(ctx, msg,
//                                         &internal_xonly)) {
//     return -3;
//   }
//   if(taptree_root) memcpy(msg + 32, taptree_root, 32);
//
//   /* 计算 tweak = tagged_hash("TapTweak", internal_xonly_bytes)
//      这里调用 secp256k1_tagged_sha256：不同版本签名可能不同（有的需要
//      ctx，有的直接是 (out, tag, taglen, msg, msglen)）
//      如果你本地的签名不同，请按实际签名调整调用。 */
//   uint8_t tweak32[32];
//   if (!secp256k1_tagged_sha256(ctx, tweak32, (const uint8_t *)"TapTweak",
//                                strlen("TapTweak"), msg, (taptree_root? 64 : 32))) {
//     return -4;
//   }
//
//   /* 使用库函数将 keypair 做 xonly_tweak_add（同样注意实际签名，名称可能为
//    * secp256k1_keypair_xonly_tweak_add） */
//   if (!secp256k1_keypair_xonly_tweak_add(ctx, &keypair, tweak32)) {
//     return -5;
//   }
//
//   /* 从 tweak 后的 keypair 提取输出 x-only pubkey 并序列化为 32 字节 */
//   secp256k1_xonly_pubkey output_xonly;
//   if (!secp256k1_keypair_xonly_pub(ctx, &output_xonly, (pk_parity? pk_parity : 0), &keypair)) {
//     return -6;
//   }
//   if (!secp256k1_xonly_pubkey_serialize(ctx, out_xonly32, &output_xonly)) {
//     return -7;
//   }
//
//   return 0;
// }
//
// static std::string rpc_get(std::string const& cmd){
//     FILE *fp = popen(cmd.c_str(), "r");
//     if (!fp) return "";
//
//     std::string out;
//     char buf[4096];
//     size_t n;
//     while ((n = fread(buf, 1, sizeof(buf), fp)) > 0)
//     {
//         out = out + std::string(buf, n);
//     }
//     int status = pclose(fp);
//     (void)status;
//
// 	if(out.back() == '\n') out.pop_back();
// 	return out;
// }
//
// int boss_desc_derive(char const *desc, lhj_extkey& extk, secp256k1_context * ctx)
// {
//     int rc;
//         char const *b = strchr(g_opt.DESC_TR, '('), *e = strchr(g_opt.DESC_TR, '/'),
//                 *ep = strchr(g_opt.DESC_TR, ')');
//     assert(b && e && b < e && ep && e < ep);
//
//     //1.base58 decode: "tprv8ZgxMBicQKsPeUtaZbdhCrgvRSB6G6XKwAzsH1AiiGNZnvMvVFmtkK3Fd3YFVmYeXAA3F5jLMR6xynRhFdM8vH8u8GESS4d7nrwTXPQp9ZJ"
//     uint8_t tprv[128] = "", str[128] = "";
//     strncpy((char *)tprv, b + 1, e - b - 1);
//     rc = boss_base58_decode((char const *)tprv, str, 78 + 4);
//     assert(rc == 0);
//     assert(memcmp(str, "\x04\x35\x83\x94", 4) == 0); /* testnet tprv */
// \
//     //2.deserialize key
//     rc = boss_deserialize_key(str + 4, extk);
//     assert(rc == 0);
//
//     //3.parse path: "/86h/1h/0h/0/*"
//     uint32_t paths[16] = {0};
//     size_t path_len = 0;
//     rc = parse_desc_path(e, ep - e, paths, &path_len);
//     assert(rc == 0 && paths[0] == (86 | HARDENED_OFFSET) &&
//            paths[1] == (1 | HARDENED_OFFSET) &&
//            paths[2] == (0 | HARDENED_OFFSET) && paths[3] == 0 &&
//            path_len == 4);
//
//     //4.test tagged hash
//     rc = tagged_hash(extk.chaincode, 32, "BIP0340/aux",
//                          strlen("BIP0340/aux"), str);
//     assert(rc == 0);
//
//     //5.derive to path
//
//     assert(ctx != nullptr);
//     for(auto i = 0; i < path_len; ++i){
//         rc = derive_priv_child(extk.key, extk.chaincode, paths[i],
//                                extk.key, extk.chaincode, ctx);
//         assert(rc == 0);
//     }
//
//     return rc;
// }
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// int restore_wallet_state(lhj_wallet& w, int exti, uint32_t range, int block,
//                          secp256k1_context *ctx)
// {
//   int rc;
//   // 6.drive children from path
//   std::map<std::string, uint32_t> spks;
//   uint8_t child_priv[32] = {};
//   uint8_t child_chaincode[32] = {};
//   for (uint32_t i = 0; i < g_opt.range; ++i) {
//     rc = derive_priv_child(w.extks[exti].key, w.extks[exti].chaincode, i, child_priv,
//                            child_chaincode, ctx);
//     assert(rc == 0);
//     /* taproot output xonly scriptPubkey */
//     uint8_t spk[32 + 2] = "\x51\x20";
//     if (derive_taproot_output_xonly(child_priv, 0, spk + 2, 0/* pk_parity */, ctx) != 0) {
//       continue;
//     }
//
//     spks[HexStr(spk)] = i;
//   }
//   // 7.rpc:getblockhash
//   // receivedm是所有的发送给自己的交易输出,sents是所有已经发送出去的交易vin,
//   // balance = receivedm - sents
//   std::set<std::string> sents;
//
//   for (int i = 0; i < g_opt.blocks; ++i) {
//     char cmd[1024] = "";
//     rpc_getblockhash(cmd, i);
//     auto h = rpc_get(cmd);
//     rpc_getblock(cmd, h);
//     h = rpc_get(cmd);
//     if(h.empty()) return -1;
//     UniValue block;
//     assert(block.read(h));
//
//     // if(i % 100 == 0)
//     // 	std::cout << cmd << std::endl << h << std::endl;
//     if (g_opt.debug && (i % 10 == 0))
//       std::cout << "\rProgress: " << i << "/" << 500 << " (" << (i * 100 / 500)
//                 << "%)" << std::flush;
//
//     // getblock verbosity=2 返回的 tx 数组，每个元素是完整交易对象
//     const UniValue &txs = block["tx"];
//     for (size_t i = 0; i < txs.size(); i++) {
//       const UniValue &tx = txs[i];
//
//       const UniValue &vins = tx["vin"];
//       if (vins.isArray() && vins.size() > 0 && vins[0].isObject() &&
//           !(vins[0].exists("coinbase"))) {
//         for (size_t j = 0; j < vins.size(); j++) {
//           const UniValue &vin = vins[j];
//           snprintf(cmd, sizeof(cmd), "%s%u", vin["txid"].get_str().c_str(),
//                    vin["vout"].getInt<uint32_t>());
//           sents.emplace(cmd);
//         }
//       }
//
//       const UniValue &vouts = tx["vout"];
//       assert(vouts.isArray());
//
//       for (size_t j = 0; j < vouts.size(); j++) {
//         const UniValue &vout = vouts[j];
//         const UniValue &spk = vout["scriptPubKey"];
//
//         // 取脚本 hex 和金额
//         std::string hex = spk["hex"].get_str();
//         // value 是 BTC 数值，UniValue 中数字以字符串存储，需转换
//         if (spks.count(hex)) {
//           snprintf(cmd, sizeof(cmd), "%s%u", tx["txid"].get_str().c_str(), vout["n"].getInt<uint32_t>());
//           auto s = vout["value"].getValStr();
//           std::erase(s, '.');
//           auto value = std::stoull(s);
//           w.utxos[cmd] = std::make_pair(value, spks[hex]);
//           w.balance += value;
//         }
//       }
//     }
//   }
//
//   for(auto iter = w.utxos.begin(); iter != w.utxos.end(); ) {
//     if (sents.count(iter->first)) {
//       w.balance -= iter->second.first;
//       iter = w.utxos.erase(iter);
//     } else {
//       ++iter;
//     }
//   }
//   if (g_opt.debug)
//     std::cout << std::endl;
//
//     return 0;
// }
//
// #include <cassert>
// #include <cstring>
// #include <functional>
// #include <iostream>
// #include <map>
// #include <stdint.h>
// #include <stdlib.h>
// #include <string.h>
// #include <string>
// #include "crypto/sha256.h"
// #include "secp256k1.h"
// #include "secp256k1_extrakeys.h"
// #include "secp256k1_schnorrsig.h"
// #include <crypto/common.h>
// #include <crypto/hex_base.h>
// #include "lhj_boss.h"
// #include <crypto/hex_base.h>
// #include "spend.h"
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// extern spend_opt g_opt;
// extern lhj_wallet g_wallet;
//
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// // # Given 2 secp256k1 PublicKey objects, construct a 2-of-2 multisig
// // taproot script. # Return raw bytes of the script (without a length byte
// // prefix) def create_multisig_script(keys: List[PublicKey]) -> bytes:
// //     # Get the 32-byte X coordinate for each key
//
// /*
//   * 构造 2-of-2 Taproot 多签脚本（不含长度前缀）
//   *
//   * 参数：
//   *   pubkey1, pubkey2: 指向 32 字节 x-only 公钥的指针
//   *   out_script:       输出缓冲区，调用者需保证至少 70 字节空间
//   *
//   * 返回：
//   *   脚本字节长度（固定为 70）
//   *
//   * 脚本结构：
//   *   0x20 <32字节 pubkey1> 0xac   // <pk1> OP_CHECKSIG
//   *   0x20 <32字节 pubkey2> 0xba   // <pk2> OP_CHECKSIGADD
//   *   0x52 0x9c                    // 2 OP_NUMEQUAL
//   */
// size_t create_multisig_script(const uint8_t pubkey1[32],
// 										  const uint8_t pubkey2[32],
// 										  uint8_t *out_script)
// {
//   size_t pos = 0;
//
//   // <pubkey1> OP_CHECKSIG
//   out_script[pos++] = 0x20; // OP_PUSHBYTES_32
//   memcpy(out_script + pos, pubkey1, 32);
//   pos += 32;
//   out_script[pos++] = 0xac; // OP_CHECKSIG
//
//   // <pubkey2> OP_CHECKSIGADD
//   out_script[pos++] = 0x20; // OP_PUSHBYTES_32
//   memcpy(out_script + pos, pubkey2, 32);
//   pos += 32;
//   out_script[pos++] = 0xba; // OP_CHECKSIGADD
//
//   // 2 OP_NUMEQUAL
//   out_script[pos++] = 0x52; // OP_2
//   out_script[pos++] = 0x9c; // OP_NUMEQUAL
//
//   return pos; // 70
// }
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// // # Given a single taproot script as a byte array, compute the taptree root hash.
// // def get_taptree_root(script: bytes) -> bytes:
// /*
//  * 计算单个 Taproot 脚本的 taptree root
//  *
//  * 参数：
//  *   script:      脚本字节数组
//  *   script_len:  脚本长度
//  *   leaf_version: 叶子版本（Tapscript 为 0xc0）
//  *   out_root:    输出 32 字节 root
//  *
//  * 返回：0 成功，-1 失败
//  */
// int get_taptree_root(const uint8_t *script, size_t script_len,
// 							uint8_t leaf_version, uint8_t out_root[32]) {
// 	if (!script || !out_root) return -1;
//
// 	// 构造待哈希数据: version || compact_size(len) || script
// 	uint8_t cs[5];
// 	size_t cs_len = encode_compact_size(script_len, cs);
//
// 	size_t buf_len = 1 + cs_len + script_len;
// 	uint8_t *buf = (uint8_t *)malloc(buf_len);
// 	if (!buf) return -1;
//
// 	size_t pos = 0;
// 	buf[pos++] = leaf_version;
// 	memcpy(buf + pos, cs, cs_len);
// 	pos += cs_len;
// 	memcpy(buf + pos, script, script_len);
//
// 	// TapLeaf = tagged_hash("TapLeaf", buf)
// 	tagged_hash(buf, buf_len, "TapLeaf", 7, out_root);
//
// 	free(buf);
// 	return 0;
// }
//
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// // # Given a secp256k1 PublicKey object and a taptree root as bytes, construct the witness program as bytes.
// // # This is a SegWit version 1 pay-to-taproot witness program:
// // # https://github.com/bitcoin/bips/blob/master/bip-0341.mediawiki#script-validation-rules
// // def get_p2tr_scriptpath_program(internal_key: PublicKey, taptree_root: bytes) -> bytes:
// //     # Get the 32-byte X coordinate from the internal public key
//
// //     # Compute the TapTweak
//
// //     # Compute the output public key by tweaking the internal key
//
// //     # Compile the version 1 witness program
// //     # https://github.com/bitcoin/bips/blob/master/bip-0141.mediawiki#user-content-Witness_program
// int get_p2tr_scriptpath_program(
//   uint8_t *out34, const uint8_t priv32[32], const uint8_t taptree_root[32], int * pk_parity,
//   secp256k1_context *ctx)
// {
//   out34[0] = 0x51; // OP_1
//   out34[1] = 0x20; // OP_PUSHBYTES_32
//   return derive_taproot_output_xonly(priv32, taptree_root, out34 + 2, pk_parity, ctx);
// }
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// // # Given an outpoint, return a serialized transaction input spending it.
// // # Use hard-coded defaults for sequence and scriptSig.
// // def input_from_utxo(txid: bytes, index: int) -> bytes:
// /*
//  * 这个函数构造一个序列化的交易输入（TxIn），用于花费给定的 outpoint。默认值遵循
//  * Bitcoin Core 惯例：nSequence = 0xffffffff，scriptSig 为空。
//  *
//  * 参数：
//  *   txid:   32 字节 txid，已按 wire 内部字节序排列
//  *   index:  输出索引（vout）
//  *   out:    输出缓冲区，至少 41 字节
//  *
//  * 返回：序列化字节数（固定 41 字节）
//  */
// size_t input_from_utxo(const uint8_t txid[32], uint32_t index, uint8_t *out) {
// 	size_t pos = 0;
//
// 	// prevout.txid: 32 字节
// 	memcpy(out + pos, txid, 32);
// 	pos += 32;
//
// 	// prevout.vout: 4 字节小端
// 	out[pos++] = (uint8_t)(index & 0xff);
// 	out[pos++] = (uint8_t)((index >> 8) & 0xff);
// 	out[pos++] = (uint8_t)((index >> 16) & 0xff);
// 	out[pos++] = (uint8_t)((index >> 24) & 0xff);
//
// 	// scriptSig: 空，CompactSize 编码为 0x00
// 	out[pos++] = 0x00;
//
// 	// nSequence: 0xffffffff（小端）
// 	out[pos++] = 0xff;
// 	out[pos++] = 0xff;
// 	out[pos++] = 0xff;
// 	out[pos++] = 0xff;
//
// 	return pos;  // 41
// }
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// // # Given an output script and value (in satoshis), return a serialized
// // transaction output.
// // def output_from_options(script: bytes, value: int) -> bytes:
// //     return value.to_bytes(8, 'little') + varint(len(script)) + script
// //
// // 比特币交易输出（TxOut）的序列化格式：
// // 		TxOut = value(8 字节小端) || scriptPubKey长度(varint) || scriptPubKey
// size_t output_from_options(uint8_t *dst, size_t cap,
// 						   const uint8_t *script, size_t script_len,
// 						   uint64_t value)
// {
// 	  if (cap < 8 + 1 + script_len) {
// 		return 0; // 缓冲区不足
// 	}
//
// 	size_t pos = 0;
//
// 	// value: 8 字节小端
// 	// for (int i = 0; i < 8; i++) out_dest[pos++] = (uint8_t)((value >> (8*i)) & 0xFF);
// 	dst[pos++] = (uint8_t)(value & 0xff);
// 	dst[pos++] = (uint8_t)((value >> 8) & 0xff);
// 	dst[pos++] = (uint8_t)((value >> 16) & 0xff);
// 	dst[pos++] = (uint8_t)((value >> 24) & 0xff);
// 	dst[pos++] = (uint8_t)((value >> 32) & 0xff);
// 	dst[pos++] = (uint8_t)((value >> 40) & 0xff);
// 	dst[pos++] = (uint8_t)((value >> 48) & 0xff);
// 	dst[pos++] = (uint8_t)((value >> 56) & 0xff);
//
// 	// scriptPubKey: CompactSize 编码长度 + 脚本字节
// 	size_t cs_len = encode_compact_size(script_len, dst + pos);
// 	pos += cs_len;
// 	memcpy(dst + pos, script, script_len);
// 	pos += script_len;
//
// 	return pos; // 返回总字节数
// }
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// int lhj_choose_utxo(lhj_utxo_t const& utxos, uint64_t& amount, uint8_t txid[32], uint32_t& vout, uint32_t &index)
// {
// 	for (const auto &item : utxos) {
// 		if (item.second.first >= amount) {
//
// 			char hex[64 + 1] = "";
// 			auto rc = sscanf(item.first.c_str(), "%64s%u", hex, &vout);
// 			assert(rc == 2);
//
// 			amount = item.second.first;
// 			index = item.second.second;
//
// 			lhj_txid_from((uint8_t *)hex, txid);
// 			return 0; // 找到合适的 UTXO
// 		}
//   }
//   return -1; // 没有找到合适的 UTXO
// }
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// // # Compute the commitment hash for a single input and return bytes to sign.
// // # This implements the BIP 341 transaction digest algorithm
// // # https://github.com/bitcoin/bips/blob/master/bip-0341.mediawiki#common-signature-message
// // # We assume only a single input and two outputs, SIGHASH_DEFAULT (which aka SIGHASH_ALL)
// // # as well as constant default values for sequence and locktime
// // def get_commitment_hash(outpoint: bytes, scriptpubkey: bytes, value: int, outputs: List[bytes], ext_flag: bytes, taptree_root=None) -> bytes:
// //     def sha256(data: bytes) -> bytes:
// //         return hashlib.new("sha256", data).digest()
//
// //     # Initialize serialization
// //     ser = bytes()
// //     # Epoch
// //     # https://github.com/bitcoin/bips/blob/master/bip-0341.mediawiki#cite_note-20
//
// //     # Control
// //     #   Hash Type (SIGHASH_DEFAULT aka SIGHASH_ALL)
//
// //     # Transaction data
// //     #   Version, default 2
//
// //     #   Locktime, default 0
//
// //     #   SHA256 of the serialization of all input outpoints (only one in our case)
//
// //     #   SHA256 of the serialization of all input amounts (only one in our case)
//
// //     #   SHA256 of all spent outputs' scriptPubKeys including length prefix (only one in our case)
//
// //     #   SHA256 of the serialization of all input nSequence, default 0xffffffff (only one in our case)
//
// //     #   SHA256 of the serialization of all outputs including length prefix
//
// //     # Data about this input
// //     #   Spend type (0 for key-path spend, 2 for script-path spend)
//
// //     #   index of this input in the transaction input vector
//
// //     # Data about this output
// //     #   (nothing needed here for key-path since we are signing SIGHASH_ALL)
// //     #   For script-path spends, extend the message
// //     #   https://github.com/bitcoin/bips/blob/master/bip-0342.mediawiki#common-signature-message-extension
//
// //         # The tapleaf hash as defined in BIP341
// //         # Since we only have one script in our tree the leaf hash *is* the tree root hash
//
// //         # A constant value 0x00 representing the current version of public keys in the tapscript signature opcode execution.
//
// //         # The opcode position of the last executed OP_CODESEPARATOR (or 0xffffffff if none executed)
//
// //     # Return the TapSighash-tagged hash of the above serialization
//
// // get_commitment_hash 的作用可以概括为：把"这笔交易要签什么"压缩成一个 32
// // 字节摘要。它是 Taproot 签名流程中连接"交易数据"和"私钥签名"的中间环节。
// //
// // 按 BIP 341 的规则，把交易中与本次签名相关的数据按固定顺序序列化，再做
// // TapSighash 标签哈希：
// //
// // epoch(0x00) || hash_type(0x00) || nVersion || nLockTime
// // || SHA256(outpoints) || SHA256(amounts) || SHA256(scriptPubKeys)
// // || SHA256(sequences) || SHA256(outputs)
// // || spend_type || input_index
// // [|| tapleaf_hash || key_version || codesep_pos]   ← 仅 script-path
// //
// // 输出 32 字节 sighash。
// #define sha256_once(d,l,out) CSHA256().Write(d,l).Finalize(out)
// int get_commitment_hash(const uint8_t *outpoint, size_t outpoint_len,
//                         const uint8_t *scriptpubkey, size_t scriptpubkey_len,
//                         uint64_t value,
//                         const uint8_t *const *outputs,
//                         const size_t *outputs_lens,
//                         size_t outputs_count,
//                         uint8_t ext_flag,
//                         const uint8_t *taptree_root,
//                         uint8_t out32[32])
// {
//     if (!outpoint || !out32) return 1;
//
//     /* --- 1. sha_outpoints = SHA256(outpoint) --- */
//     uint8_t sha_outpoints[32];
//     sha256_once(outpoint, outpoint_len, sha_outpoints);
//
//     /* --- 2. sha_amounts = SHA256(LE64(value)) --- */
//     uint8_t valbuf[8];
//     WriteLE64(valbuf, value);
//     uint8_t sha_amounts[32];
//     sha256_once(valbuf, 8, sha_amounts);
//
//     /* --- 3. sha_scriptpubkeys = SHA256(varint(len) || scriptpubkey) --- */
//     uint8_t sha_scriptpubkeys[32] = "", spksbuf[35] = "";
//     sha256_once(spksbuf, lhj_prefixbuf(spksbuf, 35, scriptpubkey, scriptpubkey_len, 0), sha_scriptpubkeys);
//     /* --- 4. sha_sequences = SHA256(LE32(0xffffffff)) --- */
//     uint8_t seqbuf[4];
//     WriteLE32(seqbuf, 0xFFFFFFFFu);
//     uint8_t sha_sequences[32];
//     sha256_once(seqbuf, 4, sha_sequences);
//
//     /* --- 5. sha_outputs = SHA256(所有输出的序列化) --- */
//     uint8_t sha_outputs[32];
//     CSHA256 sha256;
//     for (size_t i = 0; i < outputs_count; i++) {
//         if (outputs[i] && outputs_lens[i] > 0)
//             sha256.Write(outputs[i], outputs_lens[i]);
//     }
//     sha256.Finalize(sha_outputs);
//
//     /* --- 6. 组装待哈希的序列 --- */
//     /* 固定部分长度 = 1+1+4+4 + 5*32 + 1+4 = 175 */
//     size_t fixed_len = 1 + 1 + 4 + 4 + 32*5 + 1 + 4;
//     size_t total = fixed_len;
//     if (ext_flag != 0) total += 32 + 1 + 4; /* tapleaf + key_version + codesep */
//
//     uint8_t buf[256];
//     if (total > sizeof(buf)) return 2;
//
//     size_t off = 0;
//     buf[off++] = 0x00;                 /* epoch */
//     buf[off++] = 0x00;                 /* hash_type = SIGHASH_DEFAULT */
//     WriteLE32(buf + off, 2); off += 4;          /* nVersion */
//     WriteLE32(buf + off, 0); off += 4;          /* nLockTime */
//     memcpy(buf + off, sha_outpoints, 32); off += 32;
//     memcpy(buf + off, sha_amounts, 32); off += 32;
//     memcpy(buf + off, sha_scriptpubkeys, 32); off += 32; /* */
//     memcpy(buf + off, sha_sequences, 32); off += 32;
//     memcpy(buf + off, sha_outputs, 32); off += 32;
//     buf[off++] = ext_flag;             /* spend_type */
//     WriteLE32(buf + off, 0); off += 4;          /* input_index = 0 */
//
//     if (ext_flag != 0) {
//         if (!taptree_root) return 3;
//         memcpy(buf + off, taptree_root, 32); off += 32;
//         buf[off++] = 0x00;             /* key_version */
//         WriteLE32(buf + off, 0xFFFFFFFFu); off += 4; /* codesep_pos */
//     }
//
//     tagged_hash(buf, off, "TapSighash", strlen("TapSighash"), out32);
//     return 0;
// }
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// // # Given a secp256k1 PrivateKey object and TapSighash message as bytes, compute the BIP 340 Schnorr signature.
// // def sign(priv: PrivateKey, msg: bytes) -> bytes:
// /*
//  * BIP 340 Schnorr 签名。
//  * priv32:  32 字节私钥（大端）
//  * msg:     待签名消息（TapSighash，通常 32 字节）
//  * msglen:  消息长度
//  * aux32:   32 字节辅助随机数（可为 NULL，但强烈建议提供）
//  * sig64:   输出 64 字节签名（R.x || s）
//  *
//  * @return: 0 on OK
//  */
// static int schnorr_sign_bip340(const uint8_t priv32[32],
//                         const uint8_t msg[32],
//                         const uint8_t aux32[32],
//                         uint8_t sig64[64], secp256k1_context *ctx)
// {
//     secp256k1_keypair keypair;
//     if (!secp256k1_keypair_create(ctx, &keypair, priv32)) {
//         return -1;
//     }
//
//     if(!secp256k1_schnorrsig_sign32(ctx, sig64, msg, &keypair, aux32))
// 		return -2;
//     return 0;
// }
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// /* 从内部私钥 priv1 计算 tweaked 私钥（key-path，merkle_root 为空） */
// static int tweak_seckey_keypath(const uint8_t priv1[32], uint8_t tweaked[32],
//                                 secp256k1_context *ctx)
// {
//     secp256k1_keypair kp;
//     if (!secp256k1_keypair_create(ctx, &kp, priv1)) return -1;
//
//     secp256k1_xonly_pubkey xpub;
//     int parity;
//     if (!secp256k1_keypair_xonly_pub(ctx, &xpub, &parity, &kp)) return -2;
//
//     uint8_t seckey[32];
//     memcpy(seckey, priv1, 32);
//     if (parity) {
//         if (!secp256k1_ec_seckey_negate(ctx, seckey)) return -3;
//     }
//
//     /* key-path: tweak 数据只有 x(P)，不含 merkle root */
//     uint8_t xbytes[32];
//     secp256k1_xonly_pubkey_serialize(ctx, xbytes, &xpub);
//
//     uint8_t tweak[32];
//     /* tagged_hash("TapTweak", xbytes, 32) —— 用你已有的 tagged_hash */
//     tagged_hash(xbytes, 32, "TapTweak", 8, tweak);
//
//     if (!secp256k1_ec_seckey_tweak_add(ctx, seckey, tweak)) return -4;
//     memcpy(tweaked, seckey, 32);
//     return 0;
// }
//
// // # Given a secp256k1 PrivateKey object and TapSighash message to sign,
// // # compute the signature and assemble the serialized p2tr key-path witness
// // # as defined in BIP 341 (1 stack item only: signature)
// // # https://github.com/bitcoin/bips/blob/master/bip-0341.mediawiki#script-validation-rules
// // def get_p2tr_keypath_witness(priv: PrivateKey, msg: bytes) -> bytes:
//
// // BIP 341 的 key-path spend，witness 只有 1 个栈元素（64 字节签名）。witness 整体编码为：
// // varint(stack_item_count) || varint(len(item)) || item
// // 即：0x01 || 0x40 || sig[64]，共 66 字节
// size_t get_p2tr_keypath_witness(const uint8_t priv32[32],
//                         const uint8_t msg[32],
//                         const uint8_t aux32[32],
//                         uint8_t * out, size_t outlen, secp256k1_context *ctx)
// {
// 	/* 需要 1(varint count) + 1(varint len) + 64(sig) = 66 字节 */
// 	if(outlen < 66) return 0;
//
// 	uint8_t tweaked_priv[32];
// 	int rc = tweak_seckey_keypath(priv32, tweaked_priv, ctx);
// 	assert(rc == 0);
//
// 	size_t off = 0;
// 	off += encode_compact_size(1, out + off); ///* 栈元素个数 = 1 */
// 	off += encode_compact_size(64, out + off);    /* 签名长度 = 64 */
// 	if(schnorr_sign_bip340(tweaked_priv, msg, aux32, out + off, ctx) != 0 ) return 0;
// 	off += 64;
//
// 	return off;
// }
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// // # Given two secp256k1 PrivateKey objects and a transaction commitment hash to sign,
// // # compute both signatures and assemble the serialized p2tr script-path witness
// // # as defined in BIP 341 (4 stack items: signature0, signature1, script, control block)
// // # https://github.com/bitcoin/bips/blob/master/bip-0341.mediawiki#script-validation-rules
// // def get_p2tr_scriptpath_witness(privs: List[PrivateKey], msg: bytes, parity_bit: bool) -> bytes:
// //     # Push number of witness items
//
// //     # Push signatures into witness in reverse order because they will be un-reversed on the stack
//
// //     # Derive script and push bytes to witness
//
// //     # Because we only have one script in our taptree, the control block
// //     # is just the prefix byte plus the internal key, which is our NUMS point.
// /*
//  * 这个函数生成 script-path witness，包含 4 个栈元素：两个签名、tapscript、control block。
//  * varint(4)                   栈元素个数 = 4
//  * varint(len(sig1)) || sig1   第一个签名（实际执行时栈底）
//  * varint(len(sig0)) || sig0   第二个签名
//  * varint(len(script)) || script
//  * varint(len(control)) || control
//  *
//  * 生成 p2tr script-path witness（4 个栈元素）。
//  *
//  * privs:       两个 32 字节私钥（大端），privs[0] 对应脚本中先执行的签名
//  * msg:         TapSighash（32 字节）
//  * aux:         两个 32 字节 aux_rand（可为 NULL）
//  * parity_bit:  control block 的奇偶位（0 或 1）
//  * nums_pubkey: 32 字节内部公钥 x 坐标（NUMS 点）
//  * script:      tapscript 字节
//  * script_len:  tapscript 长度
//  * out:         输出缓冲区
//  * cap:         容量
//  *
//  * 返回：写入字节数；0 表示失败。
//  */
// size_t get_p2tr_scriptpath_witness(const uint8_t privs[2][32],
//                                    const uint8_t msg[32],
//                                    const uint8_t aux[2][32],
//                                    uint8_t parity_bit,
//                                    const uint8_t nums_pubkey[32],
//                                    const uint8_t *script, size_t script_len,
//                                    uint8_t *out, size_t cap, secp256k1_context *ctx)
// {
//     if (!out || !msg || !nums_pubkey || (script_len > 0 && !script))
//         return 0;
//
//     /* 先签名 */
//     uint8_t sig[2][64];
//     for (int i = 0; i < 2; i++) {
//         const uint8_t *a = aux ? aux[i] : NULL;
//         if (!(schnorr_sign_bip340(privs[i], msg, a, sig[i], ctx) == 0))
//             return 0;
//     }
//
//     /* control block: 1 字节前缀 + 32 字节内部公钥 */
//     uint8_t control[33];
//     control[0] = (uint8_t)(0xC0 | (parity_bit & 1));
//     memcpy(control + 1, nums_pubkey, 32);
//
//     /* 计算所需长度 */
//     size_t need = 1;                      /* varint(4) */
//     need += 1 + 64;                       /* varint(64) + sig1 */
//     need += 1 + 64;                       /* varint(64) + sig0 */
//     need += 9 + script_len;               /* varint(script_len) + script, 9是compactsize最大值 */
//     need += 1 + 33;                       /* varint(33) + control */
//     if (need > cap) return need;
//
//     size_t off = 0;
//     off += encode_compact_size(4, out + off);            /* 4 个栈元素 */
//
//     /* 逆序：先 sig[1]，再 sig[0] */
//     off += encode_compact_size(64, out + off);
//     memcpy(out + off, sig[1], 64); off += 64;
//
//     off += encode_compact_size(64, out + off);
//     memcpy(out + off, sig[0], 64); off += 64;
//
//     off += encode_compact_size(script_len, out + off);
//     if (script_len > 0) { memcpy(out + off, script, script_len); off += script_len; }
//
//     off += encode_compact_size(33,out + off);
//     memcpy(out + off, control, 33); off += 33;
//
//     return off;
// }
//
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// // # Create a transaction that spends a p2tr key-path utxo to a 2-of-2 multisig
// // # p2tr script-path program and return both the txid and the final transaction as hex strings
// // def spend_p2tr_keypath(state: object) -> (str, str):
// //     FEE = 1000
// //     AMT = 1000000
// //     # Choose an unspent coin worth more than 0.01 BTC
//
// //     # Create the input from the utxo
// //     # Reverse the txid hash from human-readable JSON format to bitcoin wire format
//
// //     # Compute destination output script
//
// //     # Compute taptree root
//
// //     # Compute witness program from taptree root and "NUMS" internal key
//
// //     # Get a change output script (one of our wallet's witness programs) and create a change output
//
// //     # Get the message to sign
//
// //     # Fetch the private key we need to sign with
//
// //     # Might need to negate this private key before continuing
//
// //     # Tweak the private key according to
// //     # https://github.com/bitcoin/bips/blob/master/bip-0386.mediawiki#tr
//
// //     # Sign!
//
// //     # Assemble
//
// //     # Reserialize without witness data and double-SHA256 to get the txid
// /*
//  * 输出：
//  *   txid_hex:   64 字符 + '\0' 缓冲区
//  *   tx_hex:     交易十六进制字符串缓冲区
//  *
//  * 返回：0 成功，非 0 失败
//  */
//
// /*
//  * "从哪里" "解锁资金" "花多少" "花到哪里,及找零" "花的结果"
//  */
// int lhj_p2tr_spend1(const uint8_t txid[32], uint32_t vout, uint64_t value, const uint8_t * spk, size_t spklen,
// 		std::function<size_t (const uint8_t msg[32], uint8_t * buf, size_t buflen)> witness_cb, /* in: "解锁资金" */
// 		uint64_t amount, uint64_t fee, 							/* in: "花多少" */
// 		const uint8_t * outspk, size_t outspklen, const uint8_t * chgspk, size_t chgspklen,/* out: "花到哪里,及找零"  */
// 		uint8_t txidout[32], uint8_t *txout, size_t& txoutlen,  /* "花的结果" */
// 		uint8_t ext_flag, const uint8_t * taptree_root)
// {
// 	int rc;
// 	// 交易输入（TxIn）
// 	uint8_t in0[41] = "", *inputs[1] = {in0};
// 	auto n = input_from_utxo(txid, vout, in0);
// 	assert(n == 41);
// 	size_t inputs_lens[1] =  {n};
//
// 	// 交易输出(TxOut)
// 	uint8_t out0[128] = "", change0[128] = "", *outputs[2] = {out0, change0}, msg[32] = "";
// 	size_t outputs_lens[2] =  {	output_from_options(out0, sizeof(out0), outspk, outspklen, amount),
// 								output_from_options(change0, sizeof(change0), chgspk, chgspklen, value - (amount + fee)) };
// 	assert(outputs_lens[0] > 0 && outputs_lens[1] > 0);
//
// 	//tapsighash
// 	rc = get_commitment_hash(in0, 36, spk, spklen, value, outputs, outputs_lens, 2, ext_flag, taptree_root, msg);
// 	assert(rc == 0);
//
// 	uint8_t witness0[(1 + 1 + 64) * 4], *witnesses[1] = {witness0};
// 	size_t witnesses_lens[1] =  { witness_cb(msg, witness0, sizeof(witness0)) };
//   assert(witnesses_lens[0] <= sizeof(witness0));
//
// 	n = assemble_transaction(txout, txoutlen, inputs, inputs_lens, 1, outputs, outputs_lens, 2
// 				, witnesses, witnesses_lens);
//
// 	if(!(n > 0 && n <= txoutlen))
// 		rc = -1;
// 	else{
// 		lhj_get_txid(txidout,  inputs, inputs_lens, 1, outputs, outputs_lens, 2);
// 	}
// 	txoutlen = n;
//
// 	return rc;
// }
//
// static int lhj_secp256k1_internal_xonly(secp256k1_context *ctx, const uint8_t priv[32], unsigned char *output32)
// {
//   secp256k1_keypair keypair;
//   /* 创建 keypair（私钥 -> keypair） */
//   if (!secp256k1_keypair_create(ctx, &keypair, priv)) {
//     return -1;
//   }
//
//   /* 提取 internal x-only pubkey */
//   secp256k1_xonly_pubkey internal_xonly;
//   if (!secp256k1_keypair_xonly_pub(ctx, &internal_xonly, 0,
//                                    &keypair)) {
//     return -2;
//   }
//
//   /* 序列化为 32 字节 */
//   if (!secp256k1_xonly_pubkey_serialize(ctx, output32, &internal_xonly)) {
//     return -7;
//   }
//   return 0;
// }
//
// static int spend_p2tr(lhj_wallet const& w, uint8_t txidout[2][32], uint8_t *txout[2], size_t (& txoutlen)[2],
// 						uint64_t spendvalue, uint64_t fee, secp256k1_context *ctx)
// {
// 	int rc, n;
// 	// 1.寻找一个足额的UTXO作为交易的输入
// 	uint8_t txid[32] = "";
// 	uint32_t vout = 0, index = 0;
// 	auto amount = (spendvalue + fee);
// 	rc = lhj_choose_utxo(w.utxos, amount, txid, vout, index);
// 	assert(rc == 0 && index < 2000);
//
// 	// 重建该UTXO对应的scriptPubkey
// 	uint8_t inspk[32 + 2] = "\x51\x20";
// 	uint8_t privs[2][32], chaincode1[32];
// 	rc = derive_priv_child(w.extks[0].key, w.extks[0].chaincode, index, privs[0], chaincode1, ctx);
// 	assert(rc == 0);
// 	//   assert(HexStr(std::span<uint8_t>{fspk, 34}) == "512006209a838c197efd09bc73d14d6801fb2a29532731cc0ed4458cde35f6740550");
// 	uint8_t xonly1[32];
// 	rc = derive_taproot_output_xonly(privs[0], 0/* taptree_root */, xonly1, 0/* pk_parity */, ctx);
// 	assert(rc == 0);
//   memcpy(inspk + 2, xonly1, 32);
//
// 	// seckey2, for 2of2 multisig
// 	uint8_t chaincode2[32];
// 	rc = derive_priv_child(w.extks[0].key, w.extks[0].chaincode, 1, privs[1], chaincode2, ctx);
// 	assert(rc == 0);
//   // rc = derive_taproot_output_xonly(privs[1], 0/* taptree_root */, xonly2, 0/* pk_parity */, ctx);
//   // assert(rc == 0);
//
// 	//交易输出(TxOut):(change)
// 	uint8_t chgspk[32 + 2] = "\x51\x20";
// 	memcpy(chgspk + 2, xonly1, 32);
//
// 	//keypath witness
// 	uint8_t aux32[2][32];
// 	auto keypath_witness_cb = [&](const uint8_t msg[32], uint8_t * buf, size_t buflen) {
//     	                      return get_p2tr_keypath_witness(privs[0], msg, aux32[0], buf, buflen, ctx); };
//
// 	// 构建2of2 multisig script
//   unsigned char internal_xonly1[32], internal_xonly2[32];
//   assert(0 == lhj_secp256k1_internal_xonly(ctx, privs[0], internal_xonly1));
//   assert(0 == lhj_secp256k1_internal_xonly(ctx, privs[1], internal_xonly2));
//
// 	uint8_t leaf[70] = "", spk_2of2[32 + 2] = "";
// 	n = create_multisig_script(internal_xonly1, internal_xonly2, leaf);
// 	assert(n == 70);
// 	uint8_t traptree_root[32] = "";
// 	rc = get_taptree_root(leaf, 70, 0xc0, traptree_root);
// 	assert(rc == 0);
//   int pk_parity = 0;
// 	rc = get_p2tr_scriptpath_program(spk_2of2, privs[1], traptree_root, &pk_parity, ctx);
// 	assert(rc == 0);
//
// 	// keypath spend
// 	rc	= lhj_p2tr_spend1(txid, vout, amount, inspk, 34,
// 					keypath_witness_cb,
// 					spendvalue, fee,
// 					spk_2of2, 34, chgspk, 34,
// 					txidout[0], txout[0], txoutlen[0],
// 					0/* ext_flag */, 0/* traptree_root */);
// 	assert(rc == 0);
//
// 	//keypath witness
// 	auto scriptpath_witness_cb = [&](const uint8_t msg[32], uint8_t * buf, size_t buflen) {
//       // TODO: 验证NUMS点:（NUMS 是"Nothing Up My Sleeve"，用于让 key-path 不可花费)
//     	return get_p2tr_scriptpath_witness(privs, msg, aux32, pk_parity, internal_xonly2,
//                                           leaf, 70, buf, buflen, ctx);
// 	};
//
// 	// 构建OP_RETURN script
// 	uint8_t spk_opret[] = {0x6a, 0x0b, 'h','o','n','g','j','u','n','l','i','a','o'};
//
// 	// scriptpath spend
// 	rc	= lhj_p2tr_spend1(txidout[0], 0/* vout */, spendvalue, spk_2of2, 34,
// 					scriptpath_witness_cb,
// 					0/* amount */, fee,
// 					spk_opret, sizeof(spk_opret), chgspk, 34,
// 					txidout[1], txout[1], txoutlen[1],
// 					2/* ext_flag */, traptree_root);
// 	assert(rc == 0);
//
// 	return rc;
// }
//
// int spend_p2tr_keypath(lhj_wallet const& w, uint8_t txidout[2][32], uint8_t *txout, size_t& txout_len,
// 						uint64_t value, uint64_t fee, secp256k1_context *ctx)
// {
//   int rc;
//
//   // 1.寻找一个足额的UTXO作为交易的输入
//   uint8_t txidin[32] = "";
//   uint32_t vout = 0, index = 0;
//   auto amount = (value + fee);
//   rc = lhj_choose_utxo(w.utxos, amount, txidin, vout, index);
//   assert(rc == 0 && index < 2000);
//
//   // 重建该UTXO对应的scriptPubkey
//   uint8_t fspk[32 + 2] = "\x51\x20";
//   uint8_t priv1[32], chaincode1[32];
//   rc = derive_priv_child(w.extks[0].key, w.extks[0].chaincode, index, priv1, chaincode1, ctx);
//   assert(rc == 0);
//   uint8_t xonly1[32];
//   rc = derive_taproot_output_xonly(priv1, 0, xonly1, 0/* pk_parity */, ctx);
//   assert(rc == 0);
//   memcpy(fspk + 2, xonly1, 32);
// //   assert(HexStr(std::span<uint8_t>{fspk, 34}) == "512006209a838c197efd09bc73d14d6801fb2a29532731cc0ed4458cde35f6740550");
//
//   // 2.序列化该交易输入（TxIn）
//   uint8_t in0[41] = "", *inputs[1] = {in0};
//   auto n = input_from_utxo(txidin, vout, in0);
//   assert(n == 41);
//   size_t inputs_lens[1] =  {n};
//
//   uint8_t priv2[32], chaincode2[32], xonly2[32];
//   rc = derive_priv_child(w.extks[0].key, w.extks[0].chaincode, 1, priv2, chaincode2, ctx);
//   assert(rc == 0);
//
//   derive_taproot_output_xonly(priv2, 0, xonly2, 0/* pk_parity */, ctx);
//   assert(rc == 0);
//
//   //2个交易输出(TxOut):mscript(2of2_taproot_multisig),ccript(change)
//   uint8_t leaf[70] = "", mscript[32 + 2] = "", cscript[32 + 2] = "\x51\x20";
//   memcpy(cscript + 2, xonly1, 32);
//   n = create_multisig_script(xonly1, xonly2, leaf);
//   assert(n == 70);
//   uint8_t traptree_root[32] = "";
//   rc = get_taptree_root(leaf, 70, 0xc0, traptree_root);
//   assert(rc == 0);
//   rc = get_p2tr_scriptpath_program(mscript, priv2, traptree_root, 0/* pk_parity */, ctx);
//   assert(rc == 0);
//
//   //tapsighash
//   uint8_t out0[128] = "", change0[128] = "", *outputs[2] = {out0, change0}, msg[32] = "";
//   size_t outputs_lens[2] =  {	output_from_options(out0, sizeof(out0), mscript, 34, value),
// 								output_from_options(change0, sizeof(change0), cscript, 34, amount - (value + fee)) };
//   assert(outputs_lens[0] > 0 && outputs_lens[1] > 0);
//
//   rc = get_commitment_hash(in0, 36, fspk, 34, amount, outputs, outputs_lens, 2, 0, 0/* traptree_root */, msg);
//   assert(rc == 0);
//
//   uint8_t witness0[1 + 1 + 64], *witnesses[1] = {witness0};
//   n = get_p2tr_keypath_witness(priv1, msg, 0/*aux32=*/, witness0, sizeof(witness0), ctx);
//   assert(n == 66);
//   size_t witnesses_lens[1] =  {n};
//
//   n = assemble_transaction(txout, txout_len, inputs, inputs_lens, 1, outputs, outputs_lens, 2
// 				, witnesses, witnesses_lens);
//
//   if(!(n > 0 && n <= txout_len))
// 	  rc = -1;
//   else{
// 	uint8_t h[32];
// 	CSHA256().Write(txout, n).Finalize(h);
// 	CSHA256().Write(h, 32).Finalize(txidout[1]);
// 	lhj_get_txid(txidout[0],  inputs, inputs_lens, 1, outputs, outputs_lens, 2);
//   }
//   txout_len = n;
//
//   return rc;
// }
//
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// // # Create a transaction that spends a 2-of-2 multisig p2tr script-path utxo to a
// // # an OP_RETURN output that contains YOUR GITHUB HANDLE as a string!
// // # Return the final transaction as a hex string.
// // def spend_p2tr_scriptpath(state: object, txid: str) -> str:
// //     COIN_VALUE = 1000000
// //     FEE = 1000
// //     AMT = 0
// //     # Create the input from the utxo
// //     # Reverse the txid hash from human-readable JSON format to bitcoin wire format
//
// //     # Compute destination output script and output
//
// //     # Compute change output script and output
//
// //     # Get taproot spending data
// //     #   Compute destination output script
//
// //     #   Compute taptree root
//
// //     #   Compute witness program from taptree root and "NUMS" internal key
//
// //     #   Determine if the output key (which is a tweaked internal key) has an odd Y-coordinate
//
// //     # Get the message to sign
//
// //     # Sign!
//
// //     # Assemble
//
// int spend_p2tr_scriptpath(uint8_t *txid_hex, uint8_t *tx_hex, size_t tx_hex_cap,
// 						uint8_t const *tx,
// 						uint64_t value, uint64_t fee,
//                       secp256k1_context *ctx)
// {
// 	int rc = 0;
// 	return rc;
// }
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//
// //-debug
// int boss_spend_main(int argc, char **argv)
// {
//   int rc = 0;
//   secp256k1_context *ctx = secp256k1_context_create(SECP256K1_CONTEXT_SIGN);
//
//   rc = boss_desc_derive(g_opt.DESC_TR, g_wallet.extks[0], ctx);
//   assert(rc == 0);
//
//   rc = restore_wallet_state(g_wallet, 0, 2000, 500, ctx);
//   assert(rc == 0);
//
//   if(g_opt.debug || g_opt.balance)
//   	printf("wallet_565 %.8f\n", g_wallet.balance / 100000000.0);
//   if (g_opt.balance) {
// 	  return 0;
//   }
//
//   //spend test 1,spend_p2tr完成两个spend
//   {
//     uint8_t txid[2][32] = {}, txidhex[2][65] = {};
//     uint8_t tx0[1024] = {}, tx1[1024] = {},  *txs[2] = { tx0, tx1}; size_t txslen[2] = {1024, 1024};
//
//     rc = spend_p2tr(g_wallet, txid, txs, txslen, 1000000, 1000, ctx);
//
//     assert(rc == 0);
//     for(size_t i = 0; i < 2; ++i){
//       assert(txid[i][0] != '\0');
//       assert(txslen[i] > 0  && txslen[i] <= 1024);
//     }
//
//     for(size_t i = 0; i < 2; ++i)
//       std::cout << HexStr(std::span<uint8_t>{txs[i], txslen[i]}) << std::endl;
//
//     char cmd[2048] = "";
//     if(g_opt.debug){
//       rpc_testmempoolaccept(HexStr(std::span<uint8_t>{txs[0], txslen[0]}).c_str(), HexStr(std::span<uint8_t>{txs[1], txslen[1]}).c_str());
//       std::cout << cmd << std::endl;
//     }
//     if(g_opt.debug){
//       for(size_t i = 0; i < 2; ++i){
//         lhj_txid_to(txid[i], txidhex[i]);
//         // std::cout << txidhex[i]  << std::endl;
//         rpc_sendrawtransaction(HexStr(std::span<uint8_t>{txs[i], txslen[i]}).c_str());
//         std::cout << cmd << std::endl;    }
//       }
//       // # print(bcli(f"testmempoolaccept [\"{tx1}\",\"{tx2}\"]"))
//   //   assert(0 == memcmp((char *)txidhex[0][0], "f56e000affda3122f8bef0582b524296caf390169cc18d92995c0af86cbcee71", 64));
//     // aux_rand 如果每次用不同的随机数，Schnorr 签名会变，witness 变，wtxid 就变。
//   //   assert(0 == memcmp((char *)txidhex[0][1], "b30b915dc60b8c894ddab10ceefea9f6c98d73d4a1d40c9219404e8467f4c028", 64));
//     return 0;
//   }
//   //spend test 0
//   {
//     uint8_t txid[2][2][32] = {}, txidhex[2][2][65] = {}, txs[2][1024] = {}; size_t txslen[2] = {1024, 1024};
//     rc = spend_p2tr_keypath(g_wallet, txid[0], txs[0], txslen[0], 1000000, 1000, ctx);
//     assert(rc == 0 && txslen[0] > 0 && txslen[0] <= 1024);
//
//     rc = spend_p2tr_scriptpath(txid[1][0], txs[1], sizeof(txs[1]), txid[0][0], 0, 1000, ctx);
//     assert(rc == 0);
//
//     for(size_t i = 0; i < 2; ++i)
//       std::cout << HexStr(std::span<uint8_t>{txs[i], txslen[i]}) << std::endl;
//
//       // # print(bcli(f"testmempoolaccept [\"{tx1}\",\"{tx2}\"]"))
//     lhj_txid_to(txid[0][0], txidhex[0][0]); lhj_txid_to(txid[0][1], txidhex[0][1]);
//       std::cout << txidhex[0][0] << std::endl << txidhex[0][1] << std::endl;
//
//   //   assert(0 == memcmp((char *)txidhex[0][0], "f56e000affda3122f8bef0582b524296caf390169cc18d92995c0af86cbcee71", 64));
//     // aux_rand 如果每次用不同的随机数，Schnorr 签名会变，witness 变，wtxid 就变。
//   //   assert(0 == memcmp((char *)txidhex[0][1], "b30b915dc60b8c894ddab10ceefea9f6c98d73d4a1d40c9219404e8467f4c028", 64));
//   }
//
//   secp256k1_context_destroy(ctx);
//   return rc;
// }
// //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// //-debug
// int boss_balance_main(int argc, char **argv) {
//     int rc = 0;
//
//     secp256k1_context *ctx = secp256k1_context_create(SECP256K1_CONTEXT_SIGN);
//     rc = boss_desc_derive(g_opt.DESC_TR, g_wallet.extks[0], ctx);
//     assert(rc == 0);
//
//     rc = restore_wallet_state(g_wallet, 0, 2000, 500, ctx);
//     assert(rc == 0);
//
// 	  printf("wallet_565 %.8f\n", g_wallet.balance / 100000000.0);
//
//     secp256k1_context_destroy(ctx);
//     return rc;
// }
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// test main
#ifndef NDEBUG
int test_hp_wallet_main(int argc, char **argv)
{
	int rc;
	secp256k1_context_create(SECP256K1_CONTEXT_NONE);
	// {
	// 	lhj_utxo_t utxos;
	// 	utxos["b0f49d2f30f80678c6053af09f0611420aacf20105598330cb3f0ccb8ac7d7f02"] = std::make_pair(3000000, 3);
	// 	uint8_t txid[32];
	// 	uint32_t vout = 0, index = 99;
	// 	uint64_t amount = 1000000;
	// 	rc = lhj_choose_utxo(utxos, amount, txid, vout, index);
	// 	auto hex = HexStr(std::span<uint8_t>{txid, 32});
	// 	assert(rc == 0 && (hex == "f0d7c78acb0c3fcb3083590501f2ac0a4211069ff03a05c67806f8302f9df4b0") &&
	// 			amount ==  3000000 && vout == 2 && index == 3);
	// }
	// {
	// 	uint8_t txid[32], txid2[32] = {}, txidhex[65] = "";
	// 	assert(0 == memcmp(
	// 		(char *)lhj_txid_to(lhj_txid_from((uint8_t *)"b0f49d2f30f80678c6053af09f0611420aacf20105598330cb3f0ccb8ac7d7f0", txid), txidhex),
	// 		(char *)txidhex, 64)
	// 	);
	// 	memset(txidhex, 0, 65);
	// 	assert(0 == memcmp(
	// 		lhj_txid_from(lhj_txid_to(txid, txidhex), txid2),
	// 		txid, 32)
	// 	);
	// }
	return 0;
}
/////////////////////////////////////////////////////////////////////////////////////

#endif /* NDEBUG */
#endif // LIBHP_WITH_SECP256K1