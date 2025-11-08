#ifndef BLOBS_H
#define BLOBS_H

#include "node.h"
#include "box.h"
#include <boost/math/tools/cubic_roots.hpp>
#include <array>

class Primitive {
public:
    virtual double squaredDistance(const Vector& p) const = 0;
    virtual Box getBoundingBox() const = 0;
    virtual ~Primitive() {}
protected:
};

class Point : public Primitive{
public:
    Point(): center(Vector(0)){}
    Point(const Vector& c): center(c){}
    Point(const Point& other) : center(other.center) {}

    Point& operator=(const Point& other) {
        if (this != &other) {
            center = other.center;
        }
        return *this;
    }

    double squaredDistance( const Vector& p) const{
        return SquaredNorm(p - center);
    }
    ~Point(){}
    Box getBoundingBox () const{
        return Box(center, center);
    }

    Vector center;

protected:
};

class Segment : public Primitive{
public:
    Segment(): a(Vector(0)), b(Vector(1.0)){}
    Segment(const Vector& p1, const Vector& p2): a(p1), b(p2){}
    Segment(const Segment& other) : a(other.a), b(other.b) {}

    // ✅ Opérateur d’affectation par copie
    Segment& operator=(const Segment& other) {
        if (this != &other) {   // protection auto-affectation
            a = other.a;
            b = other.b;
        }
        return *this;
    }

    double squaredDistance( const Vector& p) const{
        Vector ab = b-a;
        Vector ap = p-a;

        double proj = (ab* ap)/SquaredNorm(ab);
        if(proj<0.0){
            return SquaredNorm(ap);
        } else if (proj>1.0){
            return SquaredNorm(p-b);
        }
        Vector pSegment = a + proj * ab;
        return SquaredNorm(p - pSegment);
    }
    ~Segment(){}

    Box getBoundingBox () const{
        Vector pMin(std::min(a[0], b[0]),
                    std::min(a[1], b[1]),
                    std::min(a[2], b[2]));
        Vector pMax(std::max(a[0], b[0]),
                    std::max(a[1], b[1]),
                    std::max(a[2], b[2]));

        return Box(pMin, pMax);
    }

    Vector a;
    Vector b;

protected:
};

class Courbe : public Primitive{
public:
    Courbe() : d3(0), d2(0), d1(0), d0(0), tmin(0), tmax(1){}
    Courbe(const double& a, const double& b, const double& c, const double& d,
           const double& borneInf, const double& borneSup) : d3(a), d2(b), d1(c), d0(d), tmin(borneInf), tmax(borneSup) {}

    Vector eval(const double x)const{
        return Vector(x, d3*x*x*x + d2*x*x + d1*x + d0, 0);
    }

    // void racine(double& res1, double& res2){
    //     if (d3 == 0 && d2 == 0){ // Cas où on a un polynome de deg 1
    //         res1 = -d1/d0;
    //     } else if (d3 == 0){ // Cas où on a un polynome de deg 2
    //         double delta = d1*d1 - 4.0 * d2 * d0;
    //         res1 = (-d1 + sqrt(d1*d1 - 4.0 * d2 * d0))/(2.0 * d2);
    //         res1 = (-d1 - sqrt(d1*d1 - 4.0 * d2 * d0))/(2.0 * d2);
    //     }
    // }

    Vector deriv(double x) const {
        return Vector(1, 3*d3*x*x + 2*d2*x + d1, 0);
    }

    Vector secondDeriv(double x) const {
        return Vector(0, 6*d3*x + 2*d2, 0);
    }

    double distanceSquaredDerivative(const Vector& p, double t) const {
        Vector diff = eval(t) - p;
        return 2.0 * diff* deriv(t);
    }

    double distanceSquaredSecondDerivative(const Vector& p, double t) const {
        Vector diff = eval(t) - p;
        Vector d1 = deriv(t);
        Vector d2 = secondDeriv(t);
        return 2.0 * d1 * d1 + 2.0 * diff * d2;
    }

    double newton(const Vector& p, double t0, int maxIter=300, double tol=1e-14) const{
        double t = t0;
        for(int i=0;i<maxIter;i++){
            double ft = distanceSquaredDerivative(p,t);
            double fpt = distanceSquaredSecondDerivative(p,t);
            if(abs(fpt) < 1e-14) break;

            double tnew = t - ft/fpt;
            if(tnew < tmin) tnew = tmin;
            if(tnew > tmax) tnew = tmax;

            if(abs(tnew - t) < tol) return tnew;
            t = tnew;
        }
        return t;
        // x = cos wt, y = sin wt, z = vt periode = v*2*pi / w
    }

    double squaredDistance( const Vector& p) const{
        Vector cminp = p-eval(tmin);
        Vector cmaxp = p-eval(tmax);
        double tnewton = newton(p, (tmin + tmax)/2.0); // ou (tmin + tmax)/2.0
        Vector cnewtonp = p-eval(tnewton);

        return std::min(SquaredNorm(cminp), std::min(SquaredNorm(cmaxp), SquaredNorm(cnewtonp)));
    }

    Box getBoundingBox()const{
        return Box(Vector(0,0,0), Vector(0,0,0));
    }



protected:
    double d3;
    double d2;
    double d1;
    double d0;

    double tmin;
    double tmax;
};


class Quadrique {
public :
    Quadrique(){}
    Quadrique(const double& x, const double& y, const double& z): a(x), b(y), c(z){}
    Quadrique(Quadrique* q): a(q->a), b(q->b), c(q->c){}
    double eval(const double&t)const{
        return a*t*t + b*t + c;
    }
    double deriv(const double& t)const{
        return 2*a*t + b;
    }
    void getMinMax (double& pMin, double& pMax) const{
        pMin = std::min(eval(0), eval(1));
        pMax = std::max(eval(0), eval(1));

        if(std::abs(a) > 1e-12){
            double sommet = -b / (2.0 * a);
            if(sommet>=0.0 && sommet <= 1.0){
                pMin = std::min(pMin, eval(sommet));
                pMax = std::max(pMax, eval(sommet));
            }
        }
    }

    ~Quadrique(){}

    double a;
    double b;
    double c;

protected:
};

class QuadriqueCurve : public Primitive{
public:
    QuadriqueCurve(Quadrique* qa, Quadrique* qb, Quadrique* qc): x(qa), y(qb), z(qc) {}

    Vector eval (const double& t)const{
        return Vector(x->eval(t), y->eval(t), z->eval(t));
    }

    void addContribution (double& A, double& B, double& C, double& D, Quadrique* q, const double& p)const{
        A += 2*q->a*q->a;
        B += 3*q->a*q->b;
        C += q->b*q->b + 2*q->a*(q->c - p);
        D += q->b*(q->c - p);
    }

    double squaredDistance( const Vector& p) const{
        double A = 0, B = 0, C = 0, D = 0;
        addContribution(A, B, C, D, x, p[0]);
        addContribution(A, B, C, D, y, p[1]);
        addContribution(A, B, C, D, z, p[2]);

        std::array<double, 3> roots = boost::math::tools::cubic_roots(A, B, C, D);
        double distMin = std::min(SquaredNorm(p-eval(0)), SquaredNorm(p-eval(1)));
        for (double r : roots){
            if (r>0 && r<1){
                distMin = std::min(distMin, SquaredNorm(p-eval(r)));
            }
        }
        return distMin;
    }
    ~QuadriqueCurve(){
        delete x;
        delete y;
        delete z;
    }

    Box getBoundingBox () const{
        double xMin, xMax, yMin, yMax, zMin, zMax;
        x->getMinMax(xMin, xMax);
        y->getMinMax(yMin, yMax);
        z->getMinMax(zMin, zMax);

        return Box(Vector(xMin, yMin, zMin), Vector(xMax, yMax, zMax));
    }

protected:
    Quadrique* x;
    Quadrique* y;
    Quadrique* z;
};




//class triangle

class Blobs : public Node{
public:
    Blobs() : primitives(), rayons(), vitesses(), nbBlobs(0), threshold(0.5) {}

    Blobs(const std::vector<Primitive*>& prim, const std::vector<double>& r, const std::vector<Vector>& v, const double t):primitives(prim), rayons(r), vitesses(v), threshold(t){
        nbBlobs = prim.size();
    }
    void addBlob(Primitive* prim, const double r){
        primitives.push_back(prim);
        rayons.push_back(r);
        Vector v = Vector(
            ((rand()%100)/100.0f - 0.5f)*maxSpeed,
            ((rand()%100)/100.0f - 0.5f)*maxSpeed,
            ((rand()%100)/100.0f - 0.5f)*maxSpeed
            );
        vitesses.push_back(v);
        nbBlobs++;
    }
    double blend(const double& d) const;
    double Value(const Vector& p)const override;
    ~Blobs(){
        for (Primitive* p : primitives) {
            delete p;
        }
    }
    Box getBoundingBox () const;
    Blobs* vieillissement(const int& nbTrous);
    bool sphereTracing(Vector p0, const Vector& p2, const Vector& dir, Vector& p, const double& seuil = 0.2)const;
    std::vector<Primitive*> primitives;
    std::vector<double> rayons;
    std::vector<Vector> vitesses;
    int nbBlobs;
    double threshold;
    double maxSpeed = 1.0;

protected:


};

#endif // BLOBS_H
