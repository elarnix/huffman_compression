#include "bit_io.hpp"
#include <cassert>

BitWriter::BitWriter(std::ostream &out) : out_(out) {}

void BitWriter::write_bit(int bit) {
  current_ = static_cast<std::uint8_t>((current_ << 1) | bit);
  filled_ += 1;
  if (filled_ >= 8) {
    out_.put(static_cast<char>(current_));
    current_ = 0;
    filled_ = 0;
  }
}
void BitWriter::write_bits(std::uint64_t value, int count) {
  assert((count >= 0) && (count <= 64));
  for (int i = count - 1; i >= 0; --i) {
    write_bit(static_cast<int>((value >> i) & 1));
  }
}
void BitWriter::flush() {
  if (filled_ > 0) {
    current_ = static_cast<std::uint8_t>(current_ << (8 - filled_));
    out_.put(static_cast<char>(current_));
    filled_ = 0;
    current_ = 0;
  }
}
