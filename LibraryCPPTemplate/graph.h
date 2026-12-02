#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include <cstddef>
#include <stdexcept>
#include <istream>

#include "list.h"
#include "vector.h"
#include "iterator.h"

template <typename E, typename V>
class Graph {
public:
    typedef size_t id;

private:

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
        bool active = true;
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

        bool is_active() const {
            return active;
        }

        void deactivate() {
            active = false;
        }
    };

    typedef Vector<Vertex> Vertices;

    Vertices vertices;
    size_t count = 0;

    Vertex* findVertex(const id vertId) {
        if (vertId >= vertices.size()) return nullptr;

        Vertex& vert = vertices.get(vertId);

        if (!vert.is_active()) return nullptr;

        return &vert;
    }

    Edge* findEdge(Vertex* vert, const id to) {
        if (vert == nullptr) return nullptr;

        for (auto item = vert->getEdges().first(); item; item = item->next()) {
            if (item->data_ref().getTo() == to) return &item->data_ref();
        }
        return nullptr;
    }

    template <typename Name>
    id find_index(Vector<Name>& names, const Name& name) {
        for (id i = 0; i < names.size(); i++) {
            if (names.get(i) == name) return i;
        }
        return names.size();
    }

public:

    struct Neighbor {
        id to{};
        E value{};
    };

    class GraphIterator : public Iterator<Neighbor> {
    private:
        typename EdgeList::Item* current;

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

    explicit Graph(std::size_t size) : count(size) {
       vertices.resize(size);
    }

    size_t id_limit() const {
        return vertices.size();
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

    bool has_vertex(const id& vertId) {
        return findVertex(vertId) != nullptr;
    }

    id add_vertex(const V& value = V{}) {
        id vertId = vertices.size();

        vertices.set(vertId, value);

        count++;

        return vertId;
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
        Vertex* vert = findVertex(vertId);

        if (vert == nullptr) return false;

        for (size_t i = 0; i < vertices.size(); i++) {
            if (i != vertId) remove_edge(i, vertId);
        }

        while (vert->getEdges().first() != nullptr) {
            vert->getEdges().erase_first();
        }

        vert -> deactivate();

        count--;

        return true;
    }

    Vector<V> get_vertex_values() {
        Vector<V> values;

        values.resize(count);

        size_t index = 0;

        for (size_t i = 0; i < vertices.size(); i++) {
            if (vertices.get(i).is_active()) {
                values.set(index, vertices.get(i).getValue());
                index++;
            }
        }

        return values;
    }

    GraphIterator neighbors(const id& vertId) {
        Vertex* v = findVertex(vertId);

        if (v == nullptr) return GraphIterator(nullptr);

        return GraphIterator(v->getEdges().first());
    }

    template <typename Name>
    bool read(std::istream& input, Vector<Name>& names) {
        int vCount = 0;
        int eCount = 0;

        if ( !(input >> vCount >> eCount) ) return false;

        if ( vCount < 0 || eCount < 0 ) return false;

        Graph graph(vCount);

        Vector<Name> vertexNames;

        for (int i = 0; i < vCount; i++) {
            Name name{};
            V value{};

            if ( !(input >> name >> value) ) return false;

            if (find_index(vertexNames, name) != vertexNames.size() ) return false;

            vertexNames.set(i, name);
            graph.set_vertex_value(i, value);
        }

        for (int i = 0; i < eCount; i++) {
            Name from{}, to{};
            E value{};

            if ( !(input >> from >> to >> value) ) return false;

            id fromId = find_index(vertexNames, from);
            id toId = find_index(vertexNames, to);

            if (!graph.add_edge(fromId,toId,value)) return false;
        }

        vertices = graph.vertices;
        count = graph.count;
        names = vertexNames;

        return true;
    }

    size_t size() const {
        return count;
    }
};

#endif //GRAPH_TEMPLATE_H
