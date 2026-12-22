// Fixed-width types for describing the original 32-bit layouts on any host.
#pragma once
#include <cstddef>
#include <cstdint>
typedef std::uint8_t  u8;   typedef std::int8_t  s8;
typedef std::uint16_t u16;  typedef std::int16_t s16;
typedef std::uint32_t u32;  typedef std::int32_t s32;
typedef std::uint32_t ptr32;   // a 32-bit pointer in the original
typedef float f32; typedef double f64;
#define LAYOUT_SIZE(T, n) static_assert(sizeof(T) == (n), #T " size")
#define LAYOUT_OFFSET(T, f, n) static_assert(offsetof(T, f) == (n), #T "::" #f " offset")
#pragma pack(push, 1)
#pragma pack(pop)
// Structs use natural MSVC6 alignment (default /Zp8). Add explicit padding fields so offsets are explicit anyway.
