#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H
#include <string>
#include <cstddef>
#include <stdexcept>
#include <istream>

#include "list.h"
#include "vector.h"
#include "iterator.h"

template <typename E, typename V>
class Graph {
private:
    class Edge {
    private:
        std::string to;
        E value{};
    public:

        Edge() = default;

        Edge(const std::string& to, const E& value) : to(to), value(value) {};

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
        V value{};
        List<Edge> edges;
    public:

        Vertex() = default;

        Vertex(const std::string& name, const V& value) : name(name), value(value) {};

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

    Vertex* findVertex(const std::string& name) {
        for (auto item = vertices.first(); item; item = item->next()) {
            if (item->data_ref().getName() == name) return  &item->data_ref();
        }
        return nullptr;
    }

    Edge* findEdge(Vertex* vert, const std::string& to) {
        if (vert == nullptr) return nullptr;

        for (auto item = vert->getEdges().first(); item; item = item->next()) {
            if (item->data_ref().getTo() == to) return &item->data_ref();
        }
        return nullptr;
    }

public:

    struct Neighbor {
        std::string to;
        E value{};
    };

    class GraphIterator : public Iterator<Neighbor> {
    private:
        typename List<Edge>::Item* current;

    public:
        explicit GraphIterator(typename List<Edge>::Item* item) : current(item) {}

        bool hasNext() const override {
            return current != nullptr;
        }

        Neighbor next() override {
            if (current == nullptr) throw std::out_of_range("no next neighboor");

            Neighbor neighbor{current->data_ref().getTo(), current->data_ref().getValue()};

            current = current->next();

            return neighbor;
        }
    };

    Graph() = default;

    explicit Graph(std::size_t size) {
        for (std::size_t i = 0; i < size; i++) {
            add_vertex(std::to_string(i));
        }
    }

    bool has_edge(const std::string& from, const std::string& to) {
        Vertex* v = findVertex(from);
        return findEdge(v, to);
    }

    bool add_edge(const std::string& from, const std::string& to, const E& val = E{}) {
        Vertex* vFrom = findVertex(from);
        Vertex* vTo = findVertex(to);

        if (vFrom == nullptr || vTo == nullptr) return false;

        if (findEdge(vFrom, to) != nullptr) return false;

        vFrom->getEdges().insert(Edge(to, val));

        return true;
    }

    bool set_edge_value(const std::string& from, const std::string& to, const E& val) {
        Vertex* v = findVertex(from);
        Edge* e = findEdge(v, to);

        if (e == nullptr) return false;
        e->setValue(val);
        return true;
    }

    E get_edge_value(const std::string& from, const std::string& to) {
        Vertex* v = findVertex(from);
        Edge* e = findEdge(v, to);

        if (e == nullptr) return E{};

        return e->getValue();
    }

    bool remove_edge(const std::string& from, const std::string& to) {
        Vertex* v = findVertex(from);

        if (v == nullptr) return false;

        for (auto item = v->getEdges().first(); item; item = item->next()) {
            if (item->data_ref().getTo() == to) {
                v->getEdges().erase_next(item->prev());
                return true;
            }
        }
        return false;
    }

    bool add_vertex(const std::string& name, const V& value = V{}) {
        if (findVertex(name) != nullptr) return false;

        vertices.insert(Vertex(name, value));

        return true;
    }

    bool set_vertex_value(const std::string& name, const V& val) {
        Vertex* v = findVertex(name);

        if (v == nullptr) return false;

        v->setValue(val);

        return true;
    }

    V get_vertex_value(const std::string& name) {
        Vertex* v = findVertex(name);

        if (v == nullptr) return V{};
        return v->getValue();
    }

    bool remove_vertex(const std::string& name) {
        if (findVertex(name) == nullptr) return false;

        for (auto item = vertices.first(); item; item = item->next()) {
            List<Edge>* edges = &item->data_ref().getEdges();

            for (auto edge = edges->first(); edge; edge = edge->next()) {
                if (edge->data_ref().getTo() == name) {
                    edges->erase_next(edge->prev());
                    break;
                }
            }
        }

        for (auto item = vertices.first(); item; item = item->next()) {
            if (item->data_ref().getName() == name) {
                vertices.erase_next(item->prev());
                return true;
            }
        }
        return false;
    }

    Vector<V> get_vertex_values() {
        Vector<V> values;

        for (auto item = vertices.first(); item; item = item->next()) {
            values.set(values.size(), item->data_ref().getValue());
        }

        return values;
    }

    Vector<std::string> get_vertex_names() {
        Vector<std::string> names;

        for (auto item = vertices.first(); item; item = item->next()) {
            names.set(names.size(),item->data_ref().getName());
        }

        return names;
    }

    GraphIterator neighboors(const std::string& name) {
        Vertex* v = findVertex(name);

        if (v == nullptr) return GraphIterator(nullptr);

        return GraphIterator(v->getEdges().first());
    }

    bool read(std::istream& input) {
        int vCount = 0;
        int eCount = 0;

        if ( !(input >> vCount >> eCount) ) return false;

        if ( vCount < 0 || eCount < 0 ) return false;

        Graph graph;

        for (size_t i = 0; i < vCount; i++) {
            std::string name;
            V value{};

            if ( !(input >> name >> value) ) return false;

            if (!graph.add_vertex(name,value)) return false;
        }

        for (size_t i = 0; i < eCount; i++) {
            std::string from, to;
            E value{};

            if ( !(input >> from >> to >> value) ) return false;

            if (!graph.add_edge(from,to,value)) return false;
        }

        vertices = graph.vertices;

        return true;
    }

};

#endif //GRAPH_TEMPLATE_H
