template <typename V, typename E>
Graph<V, E>::Graph(size_t count)
{
    vertices.resize(count);
}

template <typename V, typename E>
size_t Graph<V, E>::size() const
{
    return vertices.size();
}

template <typename V, typename E>
void Graph<V, E>::check_vertex(size_t index) const
{
    if (index >= size())
        throw std::out_of_range("Invalid vertex index");
}

template <typename V, typename E>
size_t Graph<V, E>::add_vertex(V label)
{
    size_t index = size();
    vertices.resize(index + 1);
    vertices[index].label = std::move(label);
    return index;
}

template <typename V, typename E>
void Graph<V, E>::remove_vertex(size_t index)
{
    check_vertex(index);
    for (size_t from = 0; from < size(); ++from)
    {
        if (from == index)
            continue;

        remove_edge(from, index);
        auto &edges = vertices[from].outgoing;
        for (auto item = edges.first(); item; item = item->next())
        {
            if (item->data().to > index)
                --item->data().to;
        }
    }

    for (size_t i = index; i + 1 < size(); ++i)
        vertices[i] = std::move(vertices[i + 1]);
    vertices.resize(size() - 1);
}

template <typename V, typename E>
const V &Graph<V, E>::vertex_label(size_t index) const
{
    check_vertex(index);
    return vertices[index].label;
}

template <typename V, typename E>
void Graph<V, E>::set_vertex_label(size_t index, const V &label)
{
    check_vertex(index);
    vertices[index].label = label;
}

template <typename V, typename E>
Vector<V> Graph<V, E>::vertex_labels() const
{
    Vector<V> labels;
    labels.resize(size());
    for (size_t i = 0; i < size(); ++i)
        labels[i] = vertices[i].label;
    return labels;
}

template <typename V, typename E>
typename Graph<V, E>::Neighbors Graph<V, E>::neighbors(size_t from) const
{
    check_vertex(from);
    return {vertices[from].outgoing};
}

template <typename V, typename E>
const typename Graph<V, E>::Edge *Graph<V, E>::find_edge(size_t from, size_t to) const
{
    check_vertex(to);
    for (const Edge &edge : neighbors(from))
    {
        if (edge.to == to)
            return &edge;
    }
    return nullptr;
}

template <typename V, typename E>
bool Graph<V, E>::has_edge(size_t from, size_t to) const
{
    return find_edge(from, to) != nullptr;
}

template <typename V, typename E>
bool Graph<V, E>::add_edge(size_t from, size_t to, const E &label)
{
    if (has_edge(from, to))
        return false;

    auto &edges = vertices[from].outgoing;
    edges.insert_after(edges.last(), Edge{to, label});
    return true;
}

template <typename V, typename E>
bool Graph<V, E>::remove_edge(size_t from, size_t to)
{
    check_vertex(from);
    check_vertex(to);
    auto &edges = vertices[from].outgoing;
    for (auto item = edges.first(); item; item = item->next())
    {
        if (item->data().to == to)
        {
            edges.erase_next(item->prev());
            return true;
        }
    }
    return false;
}

template <typename V, typename E>
const E &Graph<V, E>::edge_label(size_t from, size_t to) const
{
    const Edge *edge = find_edge(from, to);
    if (!edge)
        throw std::out_of_range("Missing edge");
    return edge->label;
}

template <typename V, typename E>
void Graph<V, E>::set_edge_label(size_t from, size_t to, const E &label)
{
    check_vertex(from);
    check_vertex(to);
    auto &edges = vertices[from].outgoing;
    for (auto item = edges.first(); item; item = item->next())
    {
        if (item->data().to == to)
        {
            item->data().label = label;
            return;
        }
    }
    throw std::out_of_range("Missing edge");
}

template <typename V, typename E>
size_t Graph<V, E>::find_vertex(const V &label) const
{
    for (size_t i = 0; i < size(); ++i)
    {
        if (vertices[i].label == label)
            return i;
    }
    return size();
}

template <typename V, typename E>
bool Graph<V, E>::read(std::istream &input)
{
    int vertex_count, edge_count;
    if (!(input >> vertex_count >> edge_count) || vertex_count < 0 || edge_count < 0)
        return false;

    Graph parsed;
    for (int i = 0; i < vertex_count; ++i)
    {
        V label;
        if (!(input >> label) || parsed.find_vertex(label) != parsed.size())
            return false;
        parsed.add_vertex(label);
    }

    for (int i = 0; i < edge_count; ++i)
    {
        V from_label, to_label;
        E label;
        if (!(input >> from_label >> to_label >> label))
            return false;

        size_t from = parsed.find_vertex(from_label);
        size_t to = parsed.find_vertex(to_label);
        if (from == parsed.size() || to == parsed.size())
            return false;
        if (!parsed.add_edge(from, to, label))
            return false;
    }

    vertices = std::move(parsed.vertices);
    return true;
}
