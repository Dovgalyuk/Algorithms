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
    typedef size_t id;

    class Edge {
    private:
        id to{};
        E value{};
    public:

        Edge() = default;

        Edge(const id to, const E& value) : to(to), value(value) {};

        id getTo() const {
            return to;
        };

        const E& getValue() const {
            return value;
        }

        void setValue(E val) {
            this->value = val;
        }
    };

    typedef List<Edge> EdgeList;

    class Vertex {
    private:
        V value{};
        EdgeList edges;
    public:

        Vertex() = default;

        Vertex(const V& value) : value(value) {};

        const V& getValue() const {
            return value;
        }

        void setValue(V val) {
            this->value = val;
        }

        EdgeList& getEdges() {
            return edges;
        }

        const EdgeList& getEdges() const {
            return edges;
        }
    };

    typedef Vector<Vertex> Vertices;

    Vertices vertices;

    Vertex* findVertex(const id vertId) {
        if (vertId >= vertices.size()) return nullptr;

        return &vertices.get(vertId);
    }

    Edge* findEdge(Vertex* vert, const id to) {
        if (vert == nullptr) return nullptr;

        for (auto item = vert->getEdges().first(); item; item = item->next()) {
            if (item->data_ref().getTo() == to) return &item->data_ref();
        }
        return nullptr;
    }

public:

    struct Neighbor {
        id to{};
        E value{};
    };

    class GraphIterator : public Iterator<Neighbor> {
    private:
        typename List<Edge>::Item* current;

    public:
        explicit GraphIterator(typename EdgeList::Item* item) : current(item) {}

        bool hasNext() const override {
            return current != nullptr;
        }

        Neighbor next() override {
            if (current == nullptr) throw std::out_of_range("no next neighbor");

            Neighbor neighbor{current->data_ref().getTo(), current->data_ref().getValue()};

            current = current->next();

            return neighbor;
        }
    };

    Graph() = default;

    explicit Graph(std::size_t size) {
       vertices.resize(size);
    }

    bool has_edge(const id& from, const id& to) {
        Vertex* v = findVertex(from);
        return findEdge(v, to);
    }

    bool add_edge(const id& from, const id& to, const E& val = E{}) {
        Vertex* vFrom = findVertex(from);
        Vertex* vTo = findVertex(to);

        if (vFrom == nullptr || vTo == nullptr) return false;

        if (findEdge(vFrom, to) != nullptr) return false;

        vFrom->getEdges().insert(Edge(to, val));

        return true;
    }

    bool set_edge_value(const id& from, const id& to, const E& val) {
        Vertex* v = findVertex(from);
        Edge* e = findEdge(v, to);

        if (e == nullptr) return false;
        e->setValue(val);
        return true;
    }

    E get_edge_value(const id& from, const id& to) {
        Vertex* v = findVertex(from);
        Edge* e = findEdge(v, to);

        if (e == nullptr) return E{};

        return e->getValue();
    }

    bool remove_edge(const id& from, const id& to) {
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

    bool set_vertex_value(const id& vertId, const V& val) {
        Vertex* v = findVertex(vertId);

        if (v == nullptr) return false;

        v->setValue(val);

        return true;
    }

    V get_vertex_value(const id& vertId) {
        Vertex* v = findVertex(vertId);

        if (v == nullptr) return V{};
        return v->getValue();
    }

    bool remove_vertex(const id& vertId) {
        if (findVertex(vertId) == nullptr) return false;

        for (auto item = vertices.first(); item; item = item->next()) {
            List<Edge>* edges = &item->data_ref().getEdges();

            for (auto edge = edges->first(); edge; edge = edge->next()) {
                if (edge->data_ref().getTo() == vertId) {
                    edges->erase_next(edge->prev());
                    break;
                }
            }
        }

        for (auto item = vertices.first(); item; item = item->next()) {
            if (item->data_ref().getName() == vertId) {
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

    GraphIterator neighbors(const id& vertId) {
        Vertex* v = findVertex(vertId);

        if (v == nullptr) return GraphIterator(nullptr);

        return GraphIterator(v->getEdges().first());
    }

    bool read(std::istream& input) {
        int vCount = 0;
        int eCount = 0;

        if ( !(input >> vCount >> eCount) ) return false;

        if ( vCount < 0 || eCount < 0 ) return false;

        Graph graph;

        for (int i = 0; i < vCount; i++) {
            std::string name;
            V value{};

            if ( !(input >> name >> value) ) return false;

            if (!graph.add_vertex(name,value)) return false;
        }

        for (int i = 0; i < eCount; i++) {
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
