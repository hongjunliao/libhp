/*!
 * This file is PART of libhp project
 * @author hongjun.liao <docici@126.com>, @date 2026/12/30
 *
 * HD wallet,Descriptors
 * */

#ifndef HP_WALLET_H
#define HP_WALLET_H

#include "hp_config.h"
#ifdef LIBHP_WITH_SECP256K1
#include "secp256k1.h"
#include <cstdint>
#include <map>
#include <string>

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//程序运行选项
struct spend_opt{
	char const * DESC_TR = "tr(tprv8ZgxMBicQKsPeUtaZbdhCrgvRSB6G6XKwAzsH1AiiGNZnvMvVFmtkK3Fd3YFVmYeXAA3F5jLMR6xynRhFdM8vH8u8GESS4d7nrwTXPQp9ZJ/86h/1h/0h/0/*)#twn4yrj5";
	int debug = 0;  //debug?
	int balance = 0;    //show balance and exit?
	int blocks = 500;
	int range = 2000;
	const char *BITCOIN_CLI_BASE =
	"bitcoin-cli -signet -datadir=";
	std::string to_addr;
	std::string datadir={"/home/jun/bitcoin/datadir/boss"};
	uint64_t amount{200'000};
	uint32_t fee_rate{1};
};

#define rpc_getblockhash(cmd,i) do{snprintf(cmd, sizeof(cmd), \
"bitcoin-cli -signet -datadir=%s getblockhash %d", g_opt.datadir.c_str(), i);}while(0)
#define rpc_getblock(cmd,h) do{snprintf(cmd, sizeof(cmd), \
"bitcoin-cli -signet -datadir=%s getblock %s 2", g_opt.datadir.c_str(), h.c_str());}while(0)
#define rpc_testmempoolaccept(txid1, txid2) do{snprintf(cmd, sizeof(cmd), \
"bitcoin-cli -signet -datadir=%s testmempoolaccept '[\"%s\",\"%s\"]'", g_opt.datadir.c_str(), txid1, txid2);}while(0)
#define rpc_sendrawtransaction(txid1) do{snprintf(cmd, sizeof(cmd), \
"bitcoin-cli -signet -datadir=%s sendrawtransaction '%s'", g_opt.datadir.c_str(), txid1);}while(0)

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// parse from descriptor:
// "tr(tprv8ZgxMBicQKsPeUtaZbdhCrgvRSB6G6XKwAzsH1AiiGNZnvMvVFmtkK3Fd3YFVmYeXAA3F5jLMR6xynRhFdM8vH8u8GESS4d7nrwTXPQp9ZJ/86h/1h/0h/0/*)#twn4yrj5"
struct hp_extkey {
  uint8_t nDepth;
  uint8_t fingerprint[4];
  uint32_t nChild;
  uint8_t key[32];
  uint8_t chaincode[32];
};
int boss_desc_derive(char const *desc, hp_extkey& extk, secp256k1_context * ctx) ;
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//key = txid|index (without "|")
//value=satoshis,derive index
typedef std::map<std::string, std::pair<uint64_t, uint32_t>> hp_utxo_t;
// wallet
struct hp_wallet {
  hp_extkey  extks[3];
  uint64_t    balance;
  hp_utxo_t  utxos;
};

int restore_wallet_state(hp_wallet& w, int exti, uint32_t range, int block,
                         secp256k1_context *ctx) ;
// 选第一个余额超过@param amount的UTXO返回
int hp_choose_utxo(hp_utxo_t const& utxos, uint64_t& amount, uint8_t txid[32], uint32_t& vout, uint32_t &index);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// txid: "b0f49d2f30f80678c6053af09f0611420aacf20105598330cb3f0ccb8ac7d7f0" <=>  uint8_t txid[32]
uint8_t * hp_txid_from(uint8_t const txidhex[64], uint8_t txid[32]);
uint8_t * hp_txid_to(const uint8_t txid[32], uint8_t txidhex[65]);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// serialization
/*
 * 编码 CompactSize（仅需支持脚本长度，通常 < 253 字节）
 * 返回编码后的字节数
 */
size_t encode_compact_size(size_t n, uint8_t *out) ;
size_t assemble_transaction(uint8_t *txout, size_t txoutlen,
                            const uint8_t *const *inputs, const size_t *input_lens, size_t n_in,
                            const uint8_t *const *outputs, const size_t *output_lens, size_t n_out,
                            const uint8_t *const *witnesses, const size_t *witness_lens);
uint8_t * hp_get_txid(uint8_t txid[32], const uint8_t *const *inputs, const size_t *input_lens, size_t n_in,
                            const uint8_t *const *outputs, const size_t *output_lens, size_t n_out);
// 将一个buf以length(buf)为前缀序列化,mode == 0时,length(buf)为compactsize
size_t hp_prefixbuf(uint8_t * out, size_t outlen, uint8_t const * buf, size_t buflen, char mode);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int derive_priv_child(const uint8_t parent_priv32[32],
					  const uint8_t parent_chaincode[32],
					  uint32_t index, uint8_t child_priv32[32],
					  uint8_t child_chaincode[32],
					  secp256k1_context *ctx);
int derive_taproot_output_xonly(const uint8_t priv32[32], const uint8_t * taptree_root,
					 uint8_t *out_xonly32, int * pk_parity, secp256k1_context *ctx);
int tagged_hash(const uint8_t *data, size_t data_len, const char *tag, size_t tag_len, uint8_t *output) ;

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifndef NDEBUG
int test_hp_wallet_main(int argc, char **argv);
#endif /* NDEBUG */
#endif // LIBHP_WITH_SECP256K1
#endif // HP_WALLET_H
