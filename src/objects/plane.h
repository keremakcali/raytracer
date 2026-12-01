#ifndef PLANE_H
#define PLANE_H

#include <iostream>
#include "objects/object.h"
#include "common.h"

class PlaneObject : public Object
{
public:
    PlaneObject(const Material &material, const Point3 &point, const Vec3 &normal);

    RayObjIntersection rayIntersection(const Ray3 &ray, float minT, float maxT) const override;

    friend std::ostream &operator<<(std::ostream &ostr, const PlaneObject &plane);

private:
    Point3 p;
    Vec3 n;
};

#endif
