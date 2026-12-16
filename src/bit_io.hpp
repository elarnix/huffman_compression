#pragma once
#include <cstdint>
#include <istream>
#include <ostream>

class BitWriter {
public:
  explicit BitWriter(std::ostream &out);
  void write_bit(int bit);
  void write_bits(std::uint64_t value, int count);
  void flush();

private:
  std::ostream &out_;
  int filled_ = 0;
  std::uint8_t current_ = 0;
};

class BitReader {
public:
  explicit BitReader(std::istream &in);
  int read_bit();
  std::uint64_t read_bits(int count);

private:
  std::istream &in_;
  std::uint8_t current_ = 0;
  int pos_ = 8;
};
