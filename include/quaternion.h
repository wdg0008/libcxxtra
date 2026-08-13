#ifndef QUATERNION_H
#define QUATERNION_H

#include <type_traits>

class Quaternion {
public:
    constexpr Quaternion() noexcept;
    constexpr Quaternion(double w, double x, double y, double z) noexcept;

    constexpr Quaternion& operator+=(const Quaternion& other) noexcept;
    constexpr friend Quaternion operator+(Quaternion lhs, const Quaternion& rhs) noexcept;

    constexpr Quaternion& operator-=(const Quaternion& other) noexcept;
    constexpr friend Quaternion operator-(Quaternion lhs, const Quaternion& rhs) noexcept;

    constexpr Quaternion& operator*=(double scalar) noexcept; // scalar multiplication
    constexpr friend Quaternion operator*(Quaternion q, double scalar) noexcept;

    constexpr Quaternion& operator*=(const Quaternion& other) noexcept; // hamiltonian product
    constexpr friend Quaternion operator*(Quaternion lhs, const Quaternion& rhs) noexcept;

    constexpr Quaternion conjugate() const noexcept;

    constexpr double normsq() const noexcept; // squared norm

    Quaternion inverse() const;

    friend void swap(Quaternion& first, Quaternion& second) noexcept;

private:
    double w_, x_, y_, z_;
};

static_assert(std::is_nothrow_default_constructible_v<Quaternion>);
static_assert(std::is_trivially_copy_constructible_v<Quaternion>);
static_assert(std::is_trivially_copy_assignable_v<Quaternion>);
static_assert(std::is_trivially_move_constructible_v<Quaternion>);
static_assert(std::is_trivially_move_assignable_v<Quaternion>);
static_assert(std::is_trivially_destructible_v<Quaternion>);
static_assert(std::is_nothrow_swappable_v<Quaternion>);

#endif // QUATERNION_H
