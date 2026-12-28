#pragma once
#include "../gpu_link.hpp"

namespace mflashkv {
namespace detail {
struct RdmaQueue;
} // namespace detail

struct alignas(4096) LocalStorage {
    nvme::Command nvme_sq_staging[kQueueDepth];
    nvme::Completion nvme_cq_snapshot[kQueueDepth];
    uint32_t sq_doorbell_value;
    uint32_t cq_doorbell_value;
};
struct LinkRemoteDevice {
    RemoteNvme nvme{};
    RemoteMemory memory{};
    // Physically local NIC QP, logically dedicated to this remote.
    detail::RdmaQueue* connection = nullptr;
};
struct NicState {
    uint64_t sq_reclaim_index = 0;
    uint32_t sq_pending_blocks = 0; // WQEBBs, not the number of WQEs
};
struct LinkStateDevice {
    NvmeState nvme{};
    NicState nic{};
    SubmitState submit{};
    uint32_t fault = 0;
};
struct DeviceLink : IoLinkDevice {
    uint64_t link_id = 0, timeout_ns = 0;
    LinkLocalDevice local{};
    LinkRemoteDevice remote{};
    LinkStateDevice state{};
    LinkStatistics statistics{};
    LinkTransport transport = LinkTransport::RoCE;
};
} // namespace mflashkv
