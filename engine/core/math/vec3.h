
#pragma once
#include <cstdint>

namespace Boo
{

    class Quat;

    class Vec3
    {
    private:
        float _x;
        float _y;
        float _z;

    public:
        /**
         * 构造函数
         */
        Vec3();
        Vec3(float x, float y, float z);
        void set(float x, float y, float z);
        
        void setX(float x);
        void setY(float y);
        void setZ(float z);
        void min(Vec3 &v);
        void max(Vec3 &v);
        void set(Vec3 &v);
        float getX() const;
        float getY() const;
        float getZ() const;
        float len() const;
        void add(Vec3 &v);
        void subtract(Vec3 &v);
        void rotate(Quat &q);
        void normalize();
        /**
         * 析构函数 用于销毁释放内存
         */
        ~Vec3();

    public:
        static Vec3 add(Vec3 &a, Vec3 &b);
        static Vec3 subtract(const Vec3 &a, const Vec3 &b);
        static float distance(const Vec3 &a, const Vec3 &b);
        static float dot(const Vec3 &a, const Vec3 &b);
        /**
         * 计算向量长度的平方
         */
        static float lengthSqr(const Vec3 &v);
        /**
         * 计算两个向量的叉乘
         */
        static Vec3 cross(const Vec3 &a, const Vec3 &b);
        /**
         * 转换四元数
         */
        static Vec3 transformQuat(const Vec3 &v, const Quat &q);
        /**
         * 归一化
         */
        static Vec3 normalize(const Vec3 &v);
    };

} // namespace Boo
