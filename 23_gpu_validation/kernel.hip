#include <hip/hip_runtime.h>
#include <stdint.h>
extern "C" __global__ void vector_add(const uint32_t *a, const uint32_t *b, uint32_t *out, unsigned n) {
    unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) out[i] = a[i] + b[i];
}

extern "C" __global__ void vector_sub(const uint32_t *a, const uint32_t *b, uint32_t *out, unsigned n) {
    unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) out[i] = a[i] - b[i];
}

extern "C" __global__ void vector_mul(const uint32_t *a, const uint32_t *b, uint32_t *out, unsigned n) {
    unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) out[i] = a[i] * b[i];
}

extern "C" __global__ void vector_and(const uint32_t *a, const uint32_t *b, uint32_t *out, unsigned n) {
    unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) out[i] = a[i] & b[i];
}

extern "C" __global__ void vector_or(const uint32_t *a, const uint32_t *b, uint32_t *out, unsigned n) {
    unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) out[i] = a[i] | b[i];
}

extern "C" __global__ void vector_xor(const uint32_t *a, const uint32_t *b, uint32_t *out, unsigned n) {
    unsigned i = blockIdx.x * blockDim.x + threadIdx.x;
    if (i < n) out[i] = a[i] ^ b[i];
}
