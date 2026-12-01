#include "intersection.h"

#include <limits>

RayObjIntersection::RayObjIntersection(const Point3 &p, float t, const Ray3 &ray, const Vec3 &normal, const Object *obj)
    : p(p), t(t), ray(ray), normal(normal), obj(obj) {}

const RayObjIntersection RayObjIntersection::noIntersection(const Ray3 &ray) {
    return RayObjIntersection{Point3{0,0,0}, std::numeric_limits<float>::max(), ray, Vec3(0.0), nullptr};
}
