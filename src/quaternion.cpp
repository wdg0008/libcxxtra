#include "quaternion.h"
#include <utility>
#include <stdexcept>

constexpr Quaternion::Quaternion() noexcept
    : w_(1.0), x_(0.0), y_(0.0), z_(0.0)
{
}

constexpr Quaternion::Quaternion(double w, double x, double y, double z) noexcept
    : w_(w), x_(x), y_(y), z_(z)
{
}

// return reference to original object after modifying it to chain ops
constexpr Quaternion& Quaternion::operator+=(const Quaternion& other) noexcept
{
    w_ += other.w_;
    x_ += other.x_;
    y_ += other.y_;
    z_ += other.z_;
    return *this; // reference to dereferenced this pointer, which is the object
}

// pass-by-value to leverage copy elision and move semantics
constexpr Quaternion operator+(Quaternion lhs, const Quaternion& rhs) noexcept
{
    lhs += rhs;
    return lhs;
}

constexpr Quaternion& Quaternion::operator-=(const Quaternion& other) noexcept
{
    w_ -= other.w_;
    x_ -= other.x_;
    y_ -= other.y_;
    z_ -= other.z_;
    return *this;
}

constexpr Quaternion operator-(Quaternion lhs, const Quaternion& rhs) noexcept
{
    lhs -= rhs;
    return lhs;
}

constexpr Quaternion& Quaternion::operator*=(double scalar) noexcept
{
    w_ *= scalar;
    x_ *= scalar;
    y_ *= scalar;
    z_ *= scalar;
    return *this;
}

constexpr Quaternion operator*(Quaternion q, double scalar) noexcept{
    q *= scalar;
    return q;
}

constexpr Quaternion& Quaternion::operator*=(const Quaternion& other) noexcept
{
    w_ = (w_ * other.w_) - (x_ * other.x_) - (y_ * other.y_) - (z_ * other.z_);
    x_ = (w_ * other.x_) + (x_ * other.w_) + (y_ * other.z_) - (z_ * other.y_);
    y_ = (w_ * other.y_) - (x_ * other.z_) + (y_ * other.w_) + (z_ * other.x_);
    z_ = (w_ * other.z_) + (x_ * other.y_) - (y_ * other.x_) + (z_ * other.w_);
    return *this;
}

constexpr Quaternion operator*(Quaternion lhs, const Quaternion& rhs) noexcept
{
    lhs *= rhs;
    return lhs;
}

constexpr Quaternion Quaternion::conjugate() const noexcept
{
    return Quaternion(w_, -x_, -y_, -z_);
}

constexpr double Quaternion::normsq() const noexcept
{
    return (w_ * w_) + (x_ * x_) + (y_ * y_) + (z_ * z_);
}

Quaternion Quaternion::inverse() const
{
    double norm_squared = normsq();
    if (norm_squared == 0.0) {
        throw std::domain_error("Cannot compute inverse of a zero quaternion.");
    }
    Quaternion conj = conjugate();
    return conj * (1.0 / norm_squared);
}

void swap(Quaternion& first, Quaternion& second) noexcept
{
    using std::swap;
    swap(first.w_, second.w_);
    swap(first.x_, second.x_);
    swap(first.y_, second.y_);
    swap(first.z_, second.z_);
}
