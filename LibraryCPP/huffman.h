#ifndef HUFFMAN_H
#define HUFFMAN_H

#include <iosfwd>

void encode(std::istream &input, std::ostream &output);
void decode(std::istream &input, std::ostream &output);

#endif