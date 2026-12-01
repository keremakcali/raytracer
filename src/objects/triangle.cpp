#include "triangle.h"

TriangleObject::TriangleObject(const Material &material, const Vec3 &a, const Vec3 &b, const Vec3 &c)
    : Object(material), a(a), b(b), c(c)
{
    normal = (b - a).cross(c - a).normalized();
}

RayObjIntersection TriangleObject::rayIntersection(const Ray3 &ray, float minT, float maxT) const
{
    Vec3 n = normal;
    float dn = n.dot(ray.d);
    if (dn == 0)
    {
        return RayObjIntersection::noIntersection(ray);
    }
    float t = (a - ray.o).dot(n) / dn;
    if (t < minT || t > maxT) {
        return RayObjIntersection::noIntersection(ray);
    }
    Vec3 p = ray.at(t);
    if ((p - a).cross(b - a).dot(-normal) < 0 
    || (p - b).cross(c - b).dot(-normal) < 0 
    || (p - c).cross(a - c).dot(-normal) < 0)
        return RayObjIntersection::noIntersection(ray);

    return RayObjIntersection{ray.at(t), t, ray, normal, this};
}
