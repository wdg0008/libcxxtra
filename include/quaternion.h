#ifndef QUATERNION_H
#define QUATERNION_H

#include <algorithm>
#include <array>
#include <cmath>
#include <limits>
#include <ostream>
#include <stdexcept>
#include <type_traits>

template <typename T>
    requires std::is_floating_point_v<T>
class Quaternion {

public:
    using value_type = T; // broadcast how these are stored

    constexpr Quaternion() noexcept : w_(T{1}), x_(T{0}), y_(T{0}), z_(T{0}) {}
    constexpr Quaternion(T w) noexcept : w_(w), x_(T{0}), y_(T{0}), z_(T{0}) {}
    constexpr Quaternion(T w, T x, T y, T z) noexcept : w_(w), x_(x), y_(y), z_(z) {}

    static constexpr T qeps = std::numeric_limits<T>::epsilon();

    constexpr Quaternion& operator+=(const Quaternion& other) noexcept
    {
        w_ += other.w_;
        x_ += other.x_;
        y_ += other.y_;
        z_ += other.z_;
        return *this; // reference to dereferenced this pointer, which is the object
    }

    constexpr friend Quaternion operator+(Quaternion lhs, const Quaternion& rhs) noexcept
    {
        lhs += rhs;
        return lhs;
    }

    constexpr Quaternion& operator-=(const Quaternion& other) noexcept
    {
        w_ -= other.w_;
        x_ -= other.x_;
        y_ -= other.y_;
        z_ -= other.z_;
        return *this;
    }

    constexpr friend Quaternion operator-(Quaternion lhs, const Quaternion& rhs) noexcept
    {
        lhs -= rhs;
        return lhs;
    }

    constexpr Quaternion& operator*=(T scalar) noexcept
    {
        w_ *= scalar;
        x_ *= scalar;
        y_ *= scalar;
        z_ *= scalar;
        return *this;
    }

    constexpr friend Quaternion operator*(Quaternion q, T scalar) noexcept
    {
        q *= scalar;
        return q;
    }

    constexpr friend Quaternion operator*(T scalar, Quaternion q) noexcept
    {
        q *= scalar;
        return q;
    }

    constexpr Quaternion operator-() const noexcept
    {
        return Quaternion(-w_, -x_, -y_, -z_);
    }

    constexpr Quaternion& operator*=(const Quaternion& other) noexcept
    {
        const T w = (w_ * other.w_) - (x_ * other.x_) - (y_ * other.y_) - (z_ * other.z_);
        const T x = (w_ * other.x_) + (x_ * other.w_) + (y_ * other.z_) - (z_ * other.y_);
        const T y = (w_ * other.y_) - (x_ * other.z_) + (y_ * other.w_) + (z_ * other.x_);
        const T z = (w_ * other.z_) + (x_ * other.y_) - (y_ * other.x_) + (z_ * other.w_);
        w_ = w;
        x_ = x;
        y_ = y;
        z_ = z;
        return *this;
    }

    constexpr friend Quaternion operator*(Quaternion lhs, const Quaternion& rhs) noexcept
    {
        lhs *= rhs;
        return lhs;
    }

    constexpr Quaternion conjugate(void) const noexcept
    {
        return Quaternion(w_, -x_, -y_, -z_);
    }

    constexpr T norm_squared(void) const noexcept {
        return (w_ * w_) + (x_ * x_) + (y_ * y_) + (z_ * z_);
    }

    constexpr T norm(void) const noexcept {
        return std::sqrt(norm_squared());
    }

    Quaternion inverse(void) const
    {
        T normsq = norm_squared();
        if (normsq == T{0}) {
            throw std::domain_error("Cannot compute inverse of a zero quaternion.");
        }
        return conjugate() * (T{1} / normsq);
    }

    constexpr Quaternion& operator/=(T scalar)
    {
        if (scalar == T{0}) {
            throw std::domain_error("Cannot divide by zero.");
        }
        w_ /= scalar;
        x_ /= scalar;
        y_ /= scalar;
        z_ /= scalar;
        return *this;
    }

    constexpr friend Quaternion operator/(Quaternion q, T scalar)
    {
        if (scalar == T{0}) {
            throw std::domain_error("Cannot divide by zero.");
        }
        q /= scalar;
        return q;
    }

    constexpr friend Quaternion operator/(T scalar, Quaternion q)
    {
        q = q.inverse();
        q *= scalar;
        return q;
    }

    constexpr Quaternion& operator/=(const Quaternion& other)
    {
        *this *= other.inverse();
        return *this;
    }

    constexpr friend Quaternion operator/(Quaternion lhs, const Quaternion& rhs)
    {
        lhs /= rhs;
        return lhs;
    }

    constexpr T friend dot(const Quaternion& lhs, const Quaternion& rhs) noexcept
    {
        return (lhs.w_ * rhs.w_) + (lhs.x_ * rhs.x_) + (lhs.y_ * rhs.y_) + (lhs.z_ * rhs.z_);
    }

    constexpr Quaternion unit(void) const
    {
        T n = norm();
        if (n == T{0}) {
            throw std::domain_error("Cannot normalize a zero quaternion.");
        }
        return *this / n;
    }

    constexpr friend T distance(const Quaternion& lhs, const Quaternion& rhs) noexcept
    {
        return (lhs - rhs).norm();
    }

    constexpr friend T angle_4d(const Quaternion& lhs, const Quaternion& rhs)
    {
        const T cosine = std::clamp(dot(lhs.unit(), rhs.unit()), T{-1}, T{1});
        return std::acos(cosine);
    }

    constexpr friend T angle_3d(const Quaternion& lhs, const Quaternion& rhs)
    {
        const T dot_product = std::abs(dot(lhs.unit(), rhs.unit()));
        const T cosine = std::clamp(dot_product, T{0}, T{1});
        return 2*std::acos(cosine);
    }

    constexpr Quaternion rotation_to_3d(const Quaternion& target) const
    {
        Quaternion q1 = this->unit();
        Quaternion q2 = target.unit();

        if (dot(q1, q2) < T{0}) {
            q2 *= T{-1}; // Negate q2 to ensure the shortest path
        }

        return q1.inverse() * q2; // right side, frame-local rotation from q1 to q2
    }

    constexpr friend void swap(Quaternion& first, Quaternion& second) noexcept
    {
        using std::swap;
        swap(first.w_, second.w_);
        swap(first.x_, second.x_);
        swap(first.y_, second.y_);
        swap(first.z_, second.z_);
    }

    constexpr friend bool approximately_equal(const Quaternion& lhs, const Quaternion& rhs) noexcept
    {
        return approximately_equal_scalar(lhs.w_, rhs.w_) &&
               approximately_equal_scalar(lhs.x_, rhs.x_) &&
               approximately_equal_scalar(lhs.y_, rhs.y_) &&
               approximately_equal_scalar(lhs.z_, rhs.z_);
    }

    constexpr friend bool operator==(const Quaternion& lhs, const Quaternion& rhs) noexcept
    {
        return lhs.w_ == rhs.w_ &&
               lhs.x_ == rhs.x_ &&
               lhs.y_ == rhs.y_ &&
               lhs.z_ == rhs.z_;
    }

    constexpr friend bool operator!=(const Quaternion& lhs, const Quaternion& rhs) noexcept
    {
        return !(lhs == rhs);
    }

    constexpr T w(void) const noexcept { return w_; }
    constexpr T x(void) const noexcept { return x_; }
    constexpr T y(void) const noexcept { return y_; }
    constexpr T z(void) const noexcept { return z_; }

    constexpr std::array<T, 4> to_array(void) const noexcept {
        return {w_, x_, y_, z_};
    }

    static const Quaternion zero;
    static const Quaternion one;
    static const Quaternion i;
    static const Quaternion j;
    static const Quaternion k;

private:
    static constexpr bool approximately_equal_scalar(T a, T b, T epsilon = qeps) noexcept
    {
        const T diff = std::abs(a - b);
        if (diff <= epsilon)
            return true;
        return diff <= epsilon * std::max(std::abs(a), std::abs(b));
    }

    T w_, x_, y_, z_; // components as linear combinations
};

template <typename T>
    requires std::is_floating_point_v<T>
std::ostream& operator<<(std::ostream& os, const Quaternion<T>& q)
{
    return os << '('
              << q.w() << ", "
              << q.x() << ", "
              << q.y() << ", "
              << q.z() << ')';
}

template <typename T>
    requires std::is_floating_point_v<T>
inline constexpr Quaternion<T> Quaternion<T>::zero
{
    T{0}, T{0}, T{0}, T{0}
};

template <typename T>
    requires std::is_floating_point_v<T>
inline constexpr Quaternion<T> Quaternion<T>::one
{
    T{1}, T{0}, T{0}, T{0}
};

template <typename T>
    requires std::is_floating_point_v<T>
inline constexpr Quaternion<T> Quaternion<T>::i
{
    T{0}, T{1}, T{0}, T{0}
};

template <typename T>
    requires std::is_floating_point_v<T>
inline constexpr Quaternion<T> Quaternion<T>::j
{
    T{0}, T{0}, T{1}, T{0}
};

template <typename T>
    requires std::is_floating_point_v<T>
inline constexpr Quaternion<T> Quaternion<T>::k
{
    T{0}, T{0}, T{0}, T{1}
};

#endif // QUATERNION_H
