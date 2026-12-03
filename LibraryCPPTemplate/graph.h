#ifndef GRAPH_TEMPLATE_H
#define GRAPH_TEMPLATE_H

#include <cstddef>
#include <string>
#include <stdexcept>
#include <istream>
#include "list.h"
#include "vector.h"

template <typename VertexLabel, typename EdgeLabel> class Graph
{
private:
    struct Edge
    {
        std::string to;
        EdgeLabel label;

        Edge(const std::string &t, const EdgeLabel &l) : to(t), label(l) {}
    };

    typedef List<Edge> EdgeList;
    typedef typename EdgeList::Item EdgeItem;

    struct Vertex 
    {
        std::string name;
        VertexLabel label;
        EdgeList edges;

        Vertex() : name(), label() {}
        Vertex(const std::string &n, const VertexLabel &l) : name(n), label(l) {}
    };

    typedef Vector<Vertex> VertexVector;
    typedef Vector<VertexLabel> LabelVector;

    VertexVector vertices_;
    size_t find_index(const std::string &name) const
    {
        for (size_t i = 0; i < vertex_count(); i++)
            if (vertices_.get(i).name == name)
                return i;

        return vertex_count();
    }

    size_t check_vertex(const std::string &name) const
    {
        size_t index = find_index(name);
        if (index == vertex_count())
            throw std::out_of_range("Graph: no such vertex " + name);
        return index;
    }

    EdgeItem *find_edge(size_t from, const std::string &to)
    {
        EdgeList &edges = vertices_.get(from).edges;
        for (EdgeItem *item = edges.first(); item != nullptr; item = item->next())
            if (item->data().to == to)
                return item;
        return nullptr;
    }

    const EdgeItem *find_edge(size_t from, const std::string &to) const 
    {
        const EdgeList &edges = vertices_.get(from).edges;
        for (const EdgeItem *item = edges.first(); item != nullptr; item = item->next()) {
            if (item->data().to == to) 
                return item;
        }
        return nullptr;
    }

public:
    class NeighborIterator
    {
    public:
        bool valid() const { return item_ != nullptr; }

        void next() 
        { 
            if (item_ != nullptr) 
                item_ = item_->next(); 
        }

        const std::string &name() const { return item_->data().to; }

        const EdgeLabel &label() const { return item_->data().label; }

    private:
        friend class Graph<VertexLabel, EdgeLabel>;

        explicit NeighborIterator(const EdgeItem *item) : item_(item) {}
        const EdgeItem *item_;
    };
    Graph() {}

    // Number of vertices
    size_t vertex_count() const
    {
        return vertices_.size();
    }

    explicit Graph(size_t count) { resize(count); }

    Graph(size_t rows, size_t cols)
    {
        for (size_t r = 0; r < rows; r++)
            for (size_t c = 0; c < cols; c++)
                add_vertex(std::to_string(r) + "_" + std::to_string(c));
    }

    //find the Edge beetwen 2 vertices 
    bool has_edge(const std::string &from, const std::string &to) const 
    {
        size_t index = check_vertex(from);
        check_vertex(to);

        return find_edge(index, to) != nullptr;
    }

    bool add_edge(const std::string &from, const std::string &to, const EdgeLabel &label = EdgeLabel()) 
    {
        size_t index = check_vertex(from);
        check_vertex(to);

        if (find_edge(index, to) != nullptr)
            return false;

        EdgeList &edges = vertices_.get(index).edges;
        edges.insert_after(edges.last(), Edge(to, label));
        return true;
    }

    bool add_vertex(const std::string &name, const VertexLabel &label = VertexLabel()) 
    {
        if (find_index(name) != vertex_count()) 
            return false;

        vertices_.push_back(Vertex(name, label));
        return true;
    }

    bool remove_edge(const std::string &from, const std::string &to)
    {
        size_t index = check_vertex(from);
        check_vertex(to);

        EdgeItem *item = find_edge(index, to);
        if (item == nullptr)
            return false;

        vertices_.get(index).edges.erase_next(item->prev());
        return true;
    }

    void remove_vertex(const std::string &name)
    {
        size_t index = check_vertex(name);

        for (size_t i = 0; i < vertex_count(); i++)
        {
            EdgeItem *item = find_edge(i, name);
            if (item != nullptr)
                vertices_.get(i).edges.erase_next(item->prev());
        }

        vertices_.erase(index);
    }

    // Changes the number of vertices.
    void resize(size_t count)
    {
        while (vertex_count() > count)
        {
            std::string last = vertices_.get(vertex_count() - 1).name;
            remove_vertex(last);
        }

        size_t number = 0;
        while (vertex_count() < count)
        {
            add_vertex(std::to_string(number));
            number++;
        }
    }

    // Sets the label of the vertex
    void set_vertex_label(const std::string &name, const VertexLabel &label) 
    {    
        vertices_.get(check_vertex(name)).label = label;
    }

    // Returns the label of the vertex
    VertexLabel get_vertex_label(const std::string &name) const
    {
        return vertices_.get(check_vertex(name)).label;
    }

    // Sets the label of the edge
    void set_edge_label(const std::string &from, const std::string &to, const EdgeLabel &label)
    {
        EdgeItem *item = find_edge(check_vertex(from), to);
        if (item == nullptr)
            throw std::out_of_range("Graph: no such edge");

        item->data().label = label;
    }

    // Returns the label of the edge
    EdgeLabel get_edge_label(const std::string &from, const std::string &to) const 
    {
        const EdgeItem *item = find_edge(check_vertex(from), to);
        if (item == nullptr)
            throw std::out_of_range("Graph: no such edge");

        return item->data().label;
    }

    LabelVector vertex_labels() const
    {
        LabelVector labels;
        labels.resize(vertex_count());
        for (size_t i = 0; i < vertex_count(); i++)
            labels.set(i, vertices_.get(i).label);
        return labels;
    }

    // Iterator over the neighbours of the vertex
    NeighborIterator neighbors(const std::string &name) const
    {
        return NeighborIterator(vertices_.get(check_vertex(name)).edges.first());
    }

    void read(std::istream &input) 
    {
        int vertex_num, edge_num;
        input >> vertex_num >> edge_num;
        if (!input || vertex_num < 0 || edge_num < 0)
            throw std::runtime_error("Graph: bad input");

        vertices_.resize(0);   // очищаем старый граф

        for (int i = 0; i < vertex_num; i++)
        {
            std::string name;
            VertexLabel label;
            input >> name >> label;
            if (!input)
                throw std::runtime_error("Graph: bad vertex");
            add_vertex(name, label);
        }

        for (int i = 0; i < edge_num; i++)
        {
            std::string from, to;
            EdgeLabel label;
            input >> from >> to >> label;
            if (!input)
                throw std::runtime_error("Graph: bad edge");
            add_edge(from, to, label);
        }
    }
};

#endif