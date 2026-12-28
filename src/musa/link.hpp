#pragma once
#include "../gpu_link.hpp"

namespace mflashkv {
namespace detail {
// Two control segments plus six payload segments fit in two 64-byte blocks.
inline constexpr unsigned kMaxSge = 6;
struct Queue {
    volatile uint32_t* sq;
    volatile uint8_t* cq;
    volatile uint32_t *send_db, *cq_db;
    volatile uint64_t* uar;
    uint32_t sq_size, cq_size, qpn;
    // producer counts 64-byte blocks, consumer counts CQEs; pending blocks are
    // posted and not yet reclaimed by a completion.
    uint32_t producer, consumer, pending;
    uint32_t signal; // NIC block of the WQE that requests the next completion
    uint32_t bf_stride, bf_offset;
};
} // namespace detail
struct alignas(4096) LocalStorage {
    nvme::Command cmd[kQueueDepth];
    nvme::Completion cqe[kQueueDepth];
    uint32_t sq_tail, cq_head, scratch;
    uint8_t seen[kQueueDepth];
    uint16_t pending_slots[kQueueDepth];
    uint64_t dma[kQueueDepth];
};
struct LinkStateDevice {
    uint32_t fault = 0;
};
struct DeviceLink : IoLinkDevice {
    uint64_t link_id;
    detail::Queue nic;
    LocalStorage* local;
    uint32_t key, qid, nsid, lbas, depth, ssd_id;
    const uint64_t* dma;
    mflashkv_region sq, cq, data, sqdb, cqdb;
    uint64_t first, blocks;
    uint32_t max_polls, polls;
    uint32_t tail, head, phase, count;
    uint16_t cid, base;
    Operation op;
    ReadPolicy policy;
    LinkStateDevice state{};
    LinkStatistics statistics{};
};
} // namespace mflashkv
