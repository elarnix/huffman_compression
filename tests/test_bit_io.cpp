#include "bit_io.hpp"
#include "doctest.h"

#include <sstream>
#include <string>

TEST_CASE("BitWriter: eight bits become the byte 0xB0") {
  std::ostringstream buf;
  BitWriter bw(buf);

  SUBCASE("one bit at a time") {
    for (int bit : {1, 0, 1, 1, 0, 0, 0, 0}) {
      bw.write_bit(bit);
    }
  }
  SUBCASE("all eight at once") { bw.write_bits(0xB0, 8); }

  REQUIRE(buf.str().size() == 1);
  CHECK(static_cast<unsigned char>(buf.str()[0]) == 0xB0);

  bw.flush();
  CHECK(buf.str().size() == 1); // nothing left to flush
}

TEST_CASE("BitWriter: writing partial bits and flushing finishes the byte with "
          "padding") {
  std::ostringstream buf;
  BitWriter bw(buf);

  SUBCASE("one bit at a time with write_bit") {
    for (int bit : {1, 0, 1}) {
      bw.write_bit(bit);
    }
  }

  SUBCASE("all bits at once with write_bits") { bw.write_bits(0b101, 3); }

  REQUIRE(buf.str().size() == 0);
  bw.flush();

  REQUIRE(buf.str().size() == 1);
  CHECK(static_cast<unsigned char>(buf.str()[0]) == 0b10100000);
}

TEST_CASE("BitWriter: write_bits writes leading zeroes correctly") {
  std::ostringstream buf;
  BitWriter bw(buf);

  bw.write_bits(1, 3);
  bw.flush();
  REQUIRE(buf.str().size() == 1);
  CHECK(static_cast<unsigned char>(buf.str()[0]) == 0b00100000);
}

TEST_CASE("BitWriter: write_bits of length 0 writes nothing") {
  std::ostringstream buf;
  BitWriter bw(buf);

  bw.write_bits(0b010010111010101, 0);
  CHECK(buf.str().size() == 0);
  bw.flush();
  CHECK(static_cast<unsigned char>(buf.str().size()) == 0);
}
