#ifndef NODE_H
#define NODE_H

#include <vector>
#include <iostream>
#include <algorithm>

#include "mathematics.h"
#include "implicits.h"
class Node : public AnalyticScalarField{
protected:

public:
    Node(){}
    virtual double Value(const Vector& p) const = 0;
    virtual Box getBoundingBox() const = 0;
    virtual ~Node() = default;

};

class UnionNode : public Node {
public:
    UnionNode(){}
    UnionNode(Node* a, Node* b) : left(a), right(b) {}

    double Value(const Vector& p) const override {
        // La valeur implicite la plus élevée (effet de "ou")
        double va = left->Value(p);
        double vb = right->Value(p);
        return std::max(va, vb);
    }

    ~UnionNode() {
        delete left;
        delete right;
    }

    Box getBoundingBox()const{
        return Box::Union(left->getBoundingBox(), right->getBoundingBox());
    }

protected:
    Node* left;
    Node* right;
};


class IntersectionNode : public Node {
public:
    IntersectionNode(Node* a, Node* b) : left(a), right(b) {}

    double Value(const Vector& p) const override {
        // Intersection : la valeur minimale (effet de "et")
        double va = left->Value(p);
        double vb = right->Value(p);
        return std::min(va, vb);
    }

    ~IntersectionNode() {
        delete left;
        delete right;
    }

    Box getBoundingBox()const{
        return Box::Intersect(left->getBoundingBox(), right->getBoundingBox());
    }

protected:
    Node* left;
    Node* right;
};


class BlendUnionNode : public Node {
public:
    BlendUnionNode(Node* a, Node* b, double k = 0.5) : left(a), right(b), alpha(k) {}

    double Value(const Vector& p) const override {
        double va = left->Value(p);
        double vb = right->Value(p);

        // Blend lisse (mélange implicite)
        double h = std::clamp(0.5 - 0.5 * (vb - va) / alpha, 0.0, 1.0);
        return (vb + h * (va - vb)) - alpha * h * (1.0 - h);
    }

    ~BlendUnionNode() {
        delete left;
        delete right;
    }

    Box getBoundingBox()const{
        return Box::Union(left->getBoundingBox(), right->getBoundingBox());
    }

protected:
    Node* left;
    Node* right;
    double alpha; // facteur de lissage
};


class BlendIntersectNode : public Node {
public:
    BlendIntersectNode(Node* a, Node* b, double k = 0.5) : left(a), right(b), alpha(k) {}

    double Value(const Vector& p) const override {
        double va = left->Value(p);
        double vb = right->Value(p);

        // Blend lisse (mélange implicite)
        double h = std::clamp(0.5 + 0.5 * (vb - va) / alpha, 0.0, 1.0);
        return (vb + h * (va - vb)) - alpha * h * (1.0 - h);
    }

    ~BlendIntersectNode() {
        delete left;
        delete right;
    }

    Box getBoundingBox()const{
        return Box::Union(left->getBoundingBox(), right->getBoundingBox());
    }

protected:
    Node* left;
    Node* right;
    double alpha; // facteur de lissage
};

class DifferenceNode : public Node {
public:
    DifferenceNode(Node* a, Node* b) : left(a), right(b) {}

    double Value(const Vector& p) const override {
        double va = left->Value(p);
        double vb = right->Value(p);

        // Différence A - B
        return std::min(va, -vb);
    }

    ~DifferenceNode() {
        delete left;
        delete right;
    }

    Box getBoundingBox() const override {
        // Approximatif : on prend le bounding box du premier node
        // Vous pouvez affiner selon la géométrie
        return left->getBoundingBox();
    }

protected:
    Node* left;
    Node* right;
};



#endif // NODE_H
