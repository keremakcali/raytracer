#ifndef INTERSECTION_H
#define INTERSECTION_H

#include "common.h"

class Object;

class RayObjIntersection
{
public:
    RayObjIntersection(const Point3 &p, float t, const Ray3 &ray, const Vec3 &normal, const Object *obj);
    static const RayObjIntersection noIntersection(const Ray3 &ray);

    Point3 p;
    float t;
    Ray3 ray;
    Vec3 normal;
    const Object *obj;
};

#endif
