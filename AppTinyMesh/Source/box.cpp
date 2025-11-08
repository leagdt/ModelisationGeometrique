// Box

// Self include
#include "box.h"
#include<random>

/*!
\class Box box.h
\brief An axis aligned box.

The class stores the opposite two corners as vectors.
The center and the radius (diagonal vector) are computed on the
fly by inline functions.

The vertices of a box can be obtained by the Box::Vertex()
member function which returns one of the eight vertices of the box.
The two opposite corners can be obtained faster as follows:

\code
Box box(Vector(0.0,0.0,0.0),Vector(1.0,1.0,1.0)); // Unit box
Vector a=box[0]; // Lower vertex
Vector b=box[1]; // Opposite vertex
\endcode
*/

const double Box::epsilon = 1.0e-5; //!< Epsilon value used to check intersections and some round off errors.
const Box Box::Null(0.0); //!< Null box, equivalent to: \code Box(Vector(0.0)); \endcode 

const int Box::edge[24] =
{
  0,1,2,3,4,5,6,7,
  0,2,1,3,4,6,5,7,
  0,4,1,5,2,6,3,7
};

const Vector Box::normal[6] =
{
  Vector(-1.0,0.0,0.0),
  Vector(0.0,-1.0,0.0),
  Vector(0.0,0.0,-1.0),
  Vector(1.0,0.0,0.0),
  Vector(0.0, 1.0,0.0),
  Vector(0.0,0.0,1.0)
};

/*!
\brief Create a box given a center point and the half side length.
\param c Center.
\param r Half side length.
*/
Box::Box(const Vector& c, double r)
{
  a = c - Vector(r);
  b = c + Vector(r);
}

/*!
\brief Create a box given two opposite corners.

Note that this constructor does not check the coordinates of the two vectors.
Therefore, the coordinates of a should be lower than those of b.

To create the axis aligned bounding box of two vectors a and b in
the general case, one should use:
\code
Box box(Vector::Min(a,b),Vector::Max(a,b));
\endcode
\param a,b End vertices.
*/
Box::Box(const Vector& a, const Vector& b)
{
  Box::a = a;
  Box::b = b;
}

/*!
\brief Create a cube centered at the origin and of given half side length.

This is equivalent to:
\code
Box box(Vector(0.0),2.0);  // Simplified constructor Box(2.0);
\endcode
\param r Half side length.
*/
Box::Box(double r)
{
  a = -Vector(r);
  b = Vector(r);
}

/*!
\brief Creates the bounding box of a set of points.
\param v Array of vertices.
*/
Box::Box(const std::vector<Vector>& v)
{
  for (int j = 0; j < 3; j++)
  {
    a[j] = v.at(0)[j];
    b[j] = v.at(0)[j];
    for (int i = 1; i < v.size(); i++)
    {
      if (v.at(i)[j] < a[j])
      {
        a[j] = v.at(i)[j];
      }
      if (v.at(i)[j] > b[j])
      {
        b[j] = v.at(i)[j];
      }
    }
  }
}

/*!
\brief Create a box embedding two boxes.
\param x,y Argument boxes.
*/
Box::Box(const Box& x, const Box& y)
{
  a = Vector::Min(x.a, y.a);
  b = Vector::Max(x.b, y.b);
}

/*!
\brief Computes the sub-box in the n-th octant.
\param n Octant index.
*/
Box Box::Sub(int n) const
{
  Vector c = Center();
  return Box(Vector((n & 1) ? c[0] : a[0], (n & 2) ? c[1] : a[1], (n & 4) ? c[2] : a[2]),
    Vector((n & 1) ? b[0] : c[0], (n & 2) ? b[1] : c[1], (n & 4) ? b[2] : c[2]));
}

/*!
\brief Overloaded.
\param s Stream.
\param box The box.
*/
std::ostream& operator<<(std::ostream& s, const Box& box)
{
  s << "Box(" << box.a << ',' << box.b << ")";
  return s;
}

/*!
\brief Translates a box.

\param t Translation vector.
*/
void Box::Translate(const Vector& t)
{
  a += t;
  b += t;
}

/*!
\brief Scales a box.

Note that this function handles negative coefficients in
the scaling vector (by swapping coordinates if need be).
\param s Scaling.
*/
void Box::Scale(double s)
{
  a *= s;
  b *= s;

  // Swap coordinates for negative coefficients 
  if (s < 0.0)
  {
    Vector t = a;
    a = b;
    b = t;
  }
}

/*!
\brief Agrandit la boîte d’un certain rayon dans toutes les directions.
\param r Rayon d’expansion (valeur positive)
*/
void Box::Expand(double r)
{
    a -= Vector(r, r, r);
    b += Vector(r, r, r);
}

/*!
\brief Fais l'union de 2 box
\param other Box avec laquel faire l'union
*/
void Box::Union(const Box& other)
{
    a = Vector(std::min(a[0], other.a[0]),
               std::min(a[1], other.a[1]),
               std::min(a[2], other.a[2]));

    b = Vector(std::max(b[0], other.b[0]),
               std::max(b[1], other.b[1]),
               std::max(b[2], other.b[2]));
}

Box Box::Union(const Box& b1, const Box& b2)
{
    Vector newMin(std::min(b1.a[0], b2.a[0]),
                  std::min(b1.a[1], b2.a[1]),
                  std::min(b1.a[2], b2.a[2]));

    Vector newMax(std::max(b1.b[0], b2.b[0]),
                  std::max(b1.b[1], b2.b[1]),
                  std::max(b1.b[2], b2.b[2]));

    return Box(newMin, newMax);
}

/*!
\brief Fais l'intersection de 2 box
\param other Box avec laquel faire l'intersection
*/
void Box::Intersect(const Box& other)
{
    a = Vector(std::max(a[0], other.a[0]),
               std::max(a[1], other.a[1]),
               std::max(a[2], other.a[2]));

    b = Vector(std::min(b[0], other.b[0]),
               std::min(b[1], other.b[1]),
               std::min(b[2], other.b[2]));
}

Box Box::Intersect(const Box& b1, const Box& b2)
{
    Vector newMin(std::max(b1.a[0], b2.a[0]),
                  std::max(b1.a[1], b2.a[1]),
                  std::max(b1.a[2], b2.a[2]));

    Vector newMax(std::min(b1.b[0], b2.b[0]),
                  std::min(b1.b[1], b2.b[1]),
                  std::min(b1.b[2], b2.b[2]));

    return Box(newMin, newMax);
}


Vector Box::randomInsideVector() const{
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis_x(a[0], b[0]);
    std::uniform_real_distribution<> dis_y(a[1], b[1]);
    std::uniform_real_distribution<> dis_z(a[2], b[2]);

    return Vector(dis_x(gen), dis_y(gen), dis_z(gen));
}

bool Box::IntersectRay(const Vector& p0, const Vector& dir, Vector& p1, Vector& p2) const {

    double tmin = -std::numeric_limits<double>::infinity();
    double tmax = std::numeric_limits<double>::infinity();


    for (int i = 0; i < 3; ++i) {
        if (dir[i] != 0) {
            double t1 = (a[i] - p0[i]) / dir[i];
            double t2 = (b[i] - p0[i]) / dir[i];
            double tmin_axis = std::min(t1, t2);
            double tmax_axis = std::max(t1, t2);

            if (tmin_axis > tmin) tmin = tmin_axis;
            if (tmax_axis < tmax) tmax = tmax_axis;

            if (tmin > tmax) return false; // pas d'intersection
        } else {
            // direction parallèle, vérifier si point dans la boîte sur cet axe
            if (p0[i] < a[i] || p0[i] > b[i]) return false;
        }
    }

    p1 = Vector(p0[0] + tmin * dir[0], p0[1] + tmin * dir[1], p0[2] + tmin * dir[2]);
    p2 = Vector(p0[0] + tmax * dir[0], p0[1] + tmax * dir[1], p0[2] + tmax * dir[2]);

    return true;
}
