#ifndef ALGORITHMS_GRAPH_H
#define ALGORITHMS_GRAPH_H

#include <string>
#include <istream>
#include "vector.h"
#include "list.h"

template <typename VType, typename EType>
class Graph {
public:
    struct Edge {
        std::string v_name;
        EType value;
    };
private:
    struct Vertex {
        std::string name;
        VType value;
        List<Edge> edges;
    };

    using VertexItem = typename List<Vertex>::Item;
    using EdgeItem = typename List<Edge>::Item;

public:
    struct Iterator {
    private:
        EdgeItem* current;

    public:
        Iterator (EdgeItem* item = nullptr) {
            current = item;
        }

        bool has_next() const{
            return current != nullptr;
        }

        Edge next() {
            if (current != nullptr) {
                Edge edge = current->data();

                current = current->next();

                return edge;
            }

            return Edge();
        }
    };

private:
    List<Vertex> vertices;

    Vertex* find_vertex(const std::string& nameVertex) {
        VertexItem* item = vertices.first();

        while (item != nullptr) {
            if (item->data().name == nameVertex) {
                return &item->data();
            }

            item = item->next();
        }

        return nullptr;
    }

    Edge* find_edge(const std::string& first_vert, const std::string& second_vert) {
        Vertex* vert = find_vertex(first_vert);

        if (vert == nullptr) {
            return nullptr;
        }

        EdgeItem* item = vert->edges.first();

        while (item != nullptr) {
            if (item->data().v_name == second_vert) {
                return &item->data();
            }

            item = item->next();
        }

        return nullptr;
    }
public:
    Graph(size_t count = 0) {
        for (size_t i = 0; i < count; i++) {
            Vertex vert;

            vert.name = std::to_string(i);
            vert.value = VType();

            vertices.insert_after(vertices.last(), vert);
        }
    }

    Graph(size_t rows, size_t cols) {
        for (size_t i = 0; i < rows; i++) {
            for (size_t j = 0; j < cols; j++) {
                Vertex vert;

                vert.name = std::to_string(i) + "," + std::to_string(j);
                vert.value = VType();

                vertices.insert_after(vertices.last(), vert);
            }
        }
    }

    bool add_vertex(const std::string& name, VType value = VType()) {
        if (find_vertex(name) != nullptr) {
            return false;
        }

        Vertex vert;
        vert.name = name;
        vert.value = value;

        vertices.insert_after(vertices.last(), vert);

        return true;
    }

    bool add_edge(const std::string& first_vert, const std::string& second_vert, EType value) {
        Vertex* first = find_vertex(first_vert);
        Vertex* second = find_vertex(second_vert);

        if (first == nullptr || second == nullptr) {
            return false;
        }

        if (edge_exists(first_vert, second_vert)) {
            return false;
        }

        Edge edge;
        edge.v_name = second_vert;
        edge.value = value;

        first->edges.insert(edge);

        return true;
    }

    bool edge_exists(const std::string& first_vert, const std::string& second_vert) {
        return find_edge(first_vert, second_vert) != nullptr;
    }

    VType get_vertex_value(const std::string& name) {
        Vertex* vert = find_vertex(name);
        if (vert != nullptr) {
            return vert->value;
        }

        return VType();
    }

    bool set_vertex_value(const std::string& name, VType new_value) {
        Vertex* vert = find_vertex(name);

        if (vert != nullptr) {
            vert->value = new_value;
            return true;
        }

        return false;
    }

    EType get_edge_value(const std::string& first_vert, const std::string& second_vert) {
        Edge* edge = find_edge(first_vert, second_vert);

        if (edge != nullptr) {
            return edge->value;
        }

        return EType();
    }

    bool set_edge_value(const std::string& first_vert, const std::string& second_vert, EType new_value) {
        Edge* edge = find_edge(first_vert, second_vert);

        if (edge != nullptr) {
            edge->value = new_value;

            return true;
        }

        return false;
    }

    Vector<VType> get_vertex_values() {
        Vector<VType> values;

        VertexItem* item = vertices.first();

        while (item != nullptr) {
            values.set(values.size(), item->data().value);

            item = item->next();
        }

        return values;
    }

    bool remove_edge(const std::string& first_vert, const std::string& second_vert) {
        Vertex* vert = find_vertex(first_vert);

        if (vert == nullptr) {
            return false;
        }

        EdgeItem* current = vert->edges.first();
        EdgeItem* prev = nullptr;

        while (current != nullptr) {
            if (current->data().v_name == second_vert) {
                vert->edges.erase_next(prev);

                return true;
            }

            prev = current;
            current = current->next();
        }

        return false;
    }

    bool remove_vertex(const std::string& name) {
        if (find_vertex(name) != nullptr) {
            VertexItem* current = vertices.first();

            while (current != nullptr) {
                remove_edge(current->data().name, name);

                current = current->next();
            }

            current = vertices.first();
            VertexItem* prev = nullptr;

            while (current != nullptr) {
                if (current->data().name == name) {
                    vertices.erase_next(prev);

                    return true;
                }

                prev = current;
                current = current->next();
            }
        }

        return false;
    }

    Iterator neighbors(const std::string& name) {
        Vertex* vert = find_vertex(name);

        if (vert == nullptr) {
            return Iterator();
        }

        return Iterator(vert->edges.first());
    }

    void reader(std::istream& input) {
        size_t v_count;
        size_t e_count;

        input >> v_count >> e_count;

        for (size_t i = 0; i < v_count; i++) {
            std::string name;
            VType value;

            input >> name >> value;

            add_vertex(name, value);
        }

        for (size_t i = 0; i < e_count; i++) {
            std::string first;
            std::string second;
            EType value;

            input >> first >> second >> value;

            add_edge(first, second, value);
        }
    }

};

#endif //ALGORITHMS_GRAPH_H
