#include "crc32.hpp"
#include <array>
#include <cstdint>
// CRC-32 (ISO-HDLC / zlib variant): reflected polynomial 0xEDB88320
// init 0xFFFFFFFF, final XOR 0xFFFFFFFF. table-driven, one byte at a time, so
// it can be fed while streaming through the data.
// table construction inspired by https://stackoverflow.com/a/26051190
namespace {
std::array<std::uint32_t, 256> make_table() {
  std::array<std::uint32_t, 256> local_table;

  std::uint32_t polynomial = 0xEDB88320;

  for (int b = 0; b < 256; ++b) {
    std::uint32_t remainder = static_cast<std::uint32_t>(b);
    for (std::uint32_t bit = 8; bit > 0; --bit) {
      if (remainder & 1) {
        remainder = (remainder >> 1) ^ polynomial;
      } else {
        remainder = (remainder >> 1);
      }
    }
    local_table[b] = remainder;
  }
  return local_table;
}
const std::array<std::uint32_t, 256> table = make_table();
} // namespace

void CRC32::update(std::uint8_t byte) {
  state_ = table[(state_ ^ byte) & 0xFF] ^ (state_ >> 8);
}

std::uint32_t CRC32::value() const {
  std::uint32_t copy = state_;
  //  final XOR is on a copy, so that value() can be called multiple times
  return (copy ^ 0xFFFFFFFF);
}
