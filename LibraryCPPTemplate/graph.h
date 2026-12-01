#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H
#include <string>

#include "list.h"

template <typename E, typename V>
class Graph {
private:
    class Edge {
    private:
        std::string to;
        E value;
    public:

        Edge() = default;

        Edge(std::string& to, E& value) : to(to), value(value) {};

        const std::string& getTo() const {
            return to;
        };

        const E& getValue() const {
            return value;
        }

        void setValue(E val) {
            this->value = val;
        }
    };

    class Vertex {
    private:
        std::string name;
        V value;
        List<Edge> edges;
    public:

        Vertex() = default;

        Vertex(std::string& name, V& value) : name(name), value(value) {};

        const std::string& getName() const{
            return name;
        }

        const V& getValue() const {
            return value;
        }

        void setValue(V val) {
            this->value = val;
        }

        List<Edge>& getEdges() {
            return edges;
        }

        const List<Edge>& getEdges() const {
            return edges;
        }
    };

    List<Vertex> vertices;

public:
    Graph() = default;

    explicit Graph(std::size_t size) {
        for (std::size_t i = 0; i < size; i++) {
            add_vertex(std::to_string(i));
        }
    }

    bool add_vertex(std::string& name, V& value = V{});

    bool remove_vertex(std::string& name);
};

#endif //GRAPH_TEMPLATE_H
