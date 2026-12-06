#ifndef IP_H
#define IP_H

#include <stddef.h>
#include <stdint.h>

#define IP_VERSION_IPV4 4

#define IP_HDR_SIZE_MIN 20
#define IP_HDR_SIZE_MAX 60

#define IP_TOTAL_SIZE_MAX UINT16_MAX
#define IP_PAYLOAD_SIZE_MAX (IP_TOTAL_SIZE_MAX - IP_HDR_SIZE_MIN)

#define IP_ADDR_LEN 4
#define IP_ADDR_STR_LEN 16 /* "ddd.ddd.ddd.ddd\0"*/

typedef uint32_t ip_addr_t;

struct ip_hdr {
    uint8_t vhl;        // IPバージョン(4)＆ヘッダ長(4) - Version HeaderLen
    uint8_t tos;        // サービス種別(8) - Type Of Service
    uint16_t total;
    uint16_t id;
    uint16_t offset;    // フラグ(3)＆フラグメントオフセット(13) - flag & Offset
    uint8_t ttl;        // Time To Live
    uint8_t protocol;
    uint16_t sum;
    ip_addr_t src;      // 送信元
    ip_addr_t dst;      // 送信先
};

extern const ip_addr_t IP_ADDR_ANY;
extern const ip_addr_t IP_ADDR_BROADCAST;

extern int ip_addr_pton(const char *p, ip_addr_t *n);
extern char *ip_addr_ntop(ip_addr_t n, char *p, size_t size);

// IPモジュールの初期化
extern int ip_init(void);

#endif
