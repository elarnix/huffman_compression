#include "bit_io.hpp"
#include <cassert>
#include <cstdint>
#include <stdexcept>

BitWriter::BitWriter(std::ostream &out) : out_(out) {}

void BitWriter::write_bit(int bit) {
  assert(filled_ >= 0 && filled_ <= 8);
  current_ = static_cast<std::uint8_t>((current_ << 1) | bit);
  filled_ += 1;
  if (filled_ == 8) {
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

BitReader::BitReader(std::istream &in) : in_(in) {}

int BitReader::read_bit() {
  assert(pos_ >= 0 && pos_ <= 8);

  if (pos_ == 8) {
    char c;
    if (!in_.get(c)) {
      throw std::runtime_error("unexpected end of stream");
    }

    current_ = static_cast<std::uint8_t>(c);
    pos_ = 0;
  }
  int bit = ((current_ >> (7 - pos_)) & 1);
  pos_ += 1;
  return bit;
}

std::uint64_t BitReader::read_bits(int count) {
  assert(count >= 0 && count <= 64);
  std::uint64_t value = 0;
  for (int i = count - 1; i >= 0; --i) {
    int bit = read_bit();
    value = ((value << 1) | bit);
  }
  return value;
}
