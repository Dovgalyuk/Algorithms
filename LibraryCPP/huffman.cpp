#include "huffman.h"
#include "vector.h"

#include <istream>
#include <ostream>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include "priority_queue.h"
#include <memory>
#include <string>

using namespace std;
namespace {
constexpr size_t ALPHABET_SIZE = 256;
constexpr size_t MAX_NODES = 2 * ALPHABET_SIZE - 1;
struct Node {
    uint64_t weight = 0;
    unsigned char byte = 0;
    Node *left = nullptr;
    Node *right = nullptr;

    bool is_leaf() const
    {
        return left == nullptr && right == nullptr;
    }
};

struct CompareNodes {
    bool operator()(const Node *a, const Node *b) const
    {
        return a->weight < b->weight;
    }
};

class BitWriter {
public:
    explicit BitWriter(ostream &output) : output(output)
    {
    }

    void write_bit(bool bit)
    {
        buffer = static_cast<unsigned char>(
            (buffer << 1) | (bit ? 1 : 0)
        );
        count++;

        if (count == 8) {
            write_buffer();
        }
    }

    void finish()
    {
        if (count == 0) return;

        buffer = static_cast<unsigned char>(
            buffer << (8 - count)
        );
        write_buffer();
    }

private:
    ostream &output;
    unsigned char buffer = 0;
    unsigned int count = 0;

    void write_buffer()
    {
        output.put(static_cast<char>(buffer));
        if (!output) {
            throw runtime_error("output write failed");
        }

        buffer = 0;
        count = 0;
    }
};
class BitReader {
public:
    explicit BitReader(istream &input) : input(input) {}

    bool read_bit()
    {
        if (count == 0) {
            char byte;
            if (!input.get(byte)) throw runtime_error("archive read failed");
            buffer = static_cast<unsigned char>(byte);
            count = 8;
        }
        count--;
        return ((buffer >> count) & 1) != 0;
    }

private:
    istream &input;
    unsigned char buffer = 0;
    unsigned int count = 0;
};

uint64_t read_size(istream &input)
{
    uint64_t size = 0;
    for (unsigned int i = 0; i < 8; i++) {
        char byte;
        if (!input.get(byte)) throw runtime_error("archive header is incomplete");
        size |= uint64_t(static_cast<unsigned char>(byte)) << (8 * i);
    }
    return size;
}

Node *read_tree(BitReader &reader, Node *nodes, size_t &used,
                bool *seen, unsigned int depth)
{
    if (used == MAX_NODES || depth >= ALPHABET_SIZE) {
        throw runtime_error("invalid tree size");
    }
    Node *node = &nodes[used++];
    if (reader.read_bit()) {
        unsigned char byte = 0;
        for (int i = 0; i < 8; i++) {
            byte = static_cast<unsigned char>((byte << 1) | reader.read_bit());
        }
        if (seen[byte]) throw runtime_error("duplicate tree leaf");
        seen[byte] = true;
        node->byte = byte;
    } else {
        node->left = read_tree(reader, nodes, used, seen, depth + 1);
        node->right = read_tree(reader, nodes, used, seen, depth + 1);
    }
    return node;
}

void write_size(ostream &output, uint64_t size)
{
    for (unsigned int i = 0; i < 8; i++) {
        unsigned char byte = static_cast<unsigned char>(
            (size >> (8 * i)) & 0xFF
        );
        output.put(static_cast<char>(byte));
    }

    if (!output) {
        throw runtime_error("output write failed");
    }
}

void write_tree(const Node *node, BitWriter &writer)
{
    if (node->is_leaf()) {
        writer.write_bit(true);

        for (int i = 7; i >= 0; i--) {
            writer.write_bit(((node->byte >> i) & 1) != 0);
        }
        return;
    }

    writer.write_bit(false);
    write_tree(node->left, writer);
    write_tree(node->right, writer);
}

typedef PriorityQueue<Node *, CompareNodes> NodeQueue;

void build_codes(const Node *node, string &path, string *codes)
{
    if (node == nullptr) return;

    if (node->is_leaf()) {
        codes[node->byte] = path.empty() ? "0" : path;
        return;
    }

    path.push_back('0');
    build_codes(node->left, path, codes);
    path.pop_back();

    path.push_back('1');
    build_codes(node->right, path, codes);
    path.pop_back();
}
}
void encode(istream &input, ostream &output)
{
    Vector<unsigned char> data;
    uint64_t frequencies[ALPHABET_SIZE] = {};

    char symbol;
    while (input.get(symbol)) {
        unsigned char byte = static_cast<unsigned char>(symbol);

        size_t index = data.size();
        if (index == numeric_limits<size_t>::max()) {
            throw length_error("input is too large");
        }

        if (frequencies[byte] == numeric_limits<uint64_t>::max()) {
            throw overflow_error("frequency is too large");
        }

        data.resize(index + 1);
        data.at(index) = byte;
        frequencies[byte]++;
    }

    if (input.bad() || !input.eof()) {
        throw runtime_error("input read failed");
    }
    unique_ptr<Node[]> nodes(new Node[MAX_NODES]);
    size_t used = 0;
    NodeQueue queue;

    for (size_t i = 0; i < ALPHABET_SIZE; i++) {
        if (frequencies[i] == 0) continue;

        Node *node = &nodes[used++];
        node->weight = frequencies[i];
        node->byte = static_cast<unsigned char>(i);

        queue.push(node);
    }
    while (queue.size() > 1) {
        Node *left = queue.top();
        queue.pop();

        Node *right = queue.top();
        queue.pop();

        if (left->weight >
            numeric_limits<uint64_t>::max() - right->weight) {
            throw overflow_error("tree weight is too large");
        }

        Node *parent = &nodes[used++];
        parent->weight = left->weight + right->weight;
        parent->left = left;
        parent->right = right;

        queue.push(parent);
    }

    Node *root = queue.empty() ? nullptr : queue.top();

    string codes[ALPHABET_SIZE];
    string path;
    build_codes(root, path, codes);
    output.write("HUF1", 4);
    write_size(output, root == nullptr ? uint64_t(0) : root->weight);

    if (root == nullptr) return;

    BitWriter writer(output);
    write_tree(root, writer);

    for (size_t i = 0; i < data.size(); i++) {
        const string &code = codes[data.at(i)];

        for (char bit : code) {
            writer.write_bit(bit == '1');
        }
    }

    writer.finish();
}

void decode(istream &input, ostream &output)
{
    char signature[4];
    if (!input.read(signature, 4) || string(signature, 4) != "HUF1") {
        throw runtime_error("wrong archive signature");
    }
    uint64_t size = read_size(input);
    if (size == 0) return;

    unique_ptr<Node[]> nodes(new Node[MAX_NODES]);
    size_t used = 0;
    bool seen[ALPHABET_SIZE] = {};
    BitReader reader(input);
    Node *root = read_tree(reader, nodes.get(), used, seen, 0);

    for (uint64_t i = 0; i < size; i++) {
        const Node *node = root;
        if (root->is_leaf()) {
            // A single-symbol alphabet uses one zero bit per byte.
            if (reader.read_bit()) throw runtime_error("invalid single-symbol code");
        } else {
            while (!node->is_leaf()) {
                node = reader.read_bit() ? node->right : node->left;
            }
        }
        output.put(static_cast<char>(node->byte));
        if (!output) throw runtime_error("output write failed");
    }
}
