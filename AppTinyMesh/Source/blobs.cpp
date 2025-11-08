#include "blobs.h"

double Blobs::blend(const double& t) const {
    if (t > 1.0) return 0.0; // en dehors du blob
    double x = 1.0 - t;
    return x*x*x;
}

double Blobs::Value(const Vector& p) const {

    double distUnion = std::numeric_limits<double>::infinity();
    double val = 0;
    for(int i = 0; i<nbBlobs; i++){
        double d = primitives[i]->squaredDistance(p); // distance euclidienne
        double t = d / (rayons[i]*rayons[i]);                     // normalisation

        double signe = (rayons[i] >= 0) ? 1.0 : -1.0;
        val += signe * blend(t);
        distUnion = std::min(distUnion, sqrt(d));
        //val += blend(t);
    }
    if(val > 0)
        return val - threshold;
    else
        return -distUnion- threshold ;
}

Box Blobs::getBoundingBox() const {
    if (primitives.empty())
        return Box(Vector(0, 0, 0), Vector(0, 0, 0));

    // Initialisation avec la première primitive
    Box globalBox = primitives[0]->getBoundingBox();
    globalBox.Expand(rayons[0] - rayons[0] *threshold); // élargit selon le rayon du blob

    // Parcours des autres blobs
    for (size_t i = 1; i < primitives.size(); ++i) {
        Box b = primitives[i]->getBoundingBox();
        b.Expand(rayons[i]- rayons[i] *threshold); // prend en compte le rayon du blob

        globalBox.Union(b);
    }

    return globalBox;
}


Blobs* Blobs::vieillissement(const int& nbTrous){
    Blobs* droites = new Blobs();
    Box boundingBox = getBoundingBox();
    for(int i = 0; i<nbTrous; i++){
        Vector point = boundingBox.randomInsideVector();
        Vector dir = random_direction();
        //addBlob(new Point(point), 0.5);
        // addBlob(new Segment(point, point+dir), 0.25);
        Vector p1, p2;
        if(!boundingBox.IntersectRay(point, dir, p1, p2))
            continue;

        Vector p (0);
        droites->addBlob(new Segment(p1, p2), 0.15);
        droites->addBlob(new Point(p1), 0.3);
        if (sphereTracing(p1, p2, dir, p)){
            static std::random_device rd;
            static std::mt19937 gen(rd());
            std::uniform_real_distribution<> dis_ray(0.2, 0.5);
            addBlob(new Point(p), -dis_ray(gen));


            printf("je fais un trou ici : ( %f, %f, %f)\n \n", p[0], p[1], p[2]);
        }

    }
    return droites;
}

bool Blobs::sphereTracing(Vector p0, const Vector& p2, const Vector& dir, Vector& p, const double& seuil) const{
    double d, distMax;
    int n = 0;
    do{
        d = Value(p0);
        distMax = Norm(p2-p0);
        p = p0 + (-d)*dir;
        p0 = p;
        n++;
    }while((std::abs(d)<distMax) && (std::abs(d)>seuil) && (n<15));
    return std::abs(d)<= seuil;
}
