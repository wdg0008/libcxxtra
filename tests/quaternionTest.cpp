#include "quaternion.h"
#include <iostream>
#include <cmath>
#include <cassert>

using QF = Quaternion<float>;
using QD = Quaternion<double>;
using QL = Quaternion<long double>;
using std::endl;
using std::cout;

int main(int argc, char* argv[])
{
    QF qf_a(1.0f, 2.0f, 3.0f, 4.0f);
    QF qf_b(5.0f, 6.0f, 7.0f, 8.0f);
    float f = 3.0f;

    QD qd_a(1.0, 2.0, 3.0, 4.0);
    QD qd_b(5.0, 6.0, 7.0, 8.0);
    double d = 3.0;

    QL ql_a(1.0L, 2.0L, 3.0L, 4.0L);
    QL ql_b(5.0L, 6.0L, 7.0L, 8.0L);
    long double l = 3.0L;

    cout << "Sum of a+b:" << endl;
    cout << "QF result: " << qf_a + qf_b << endl;
    cout << "QD result: " << qd_a + qd_b << endl;
    cout << "QL result: " << ql_a + ql_b << endl;
    cout << endl;

    cout << "Difference of a-b:" << endl;
    cout << "QF result: " << qf_a - qf_b << endl;
    cout << "QD result: " << qd_a - qd_b << endl;
    cout << "QL result: " << ql_a - ql_b << endl;
    cout << endl;

    cout << "Difference of b-a:" << endl;
    cout << "QF result: " << qf_b - qf_a << endl;
    cout << "QD result: " << qd_b - qd_a << endl;
    cout << "QL result: " << ql_b - ql_a << endl;
    cout << endl;

    cout << "Scalar multiplication of a:" << endl;
    cout << "QF result: " << f * qf_a << endl;
    cout << "QD result: " << d * qd_a << endl;
    cout << "QL result: " << l * ql_a << endl;
    cout << endl;

    cout << "Scalar multiplication of b:" << endl;
    cout << "QF result: " << f * qf_b << endl;
    cout << "QD result: " << d * qd_b << endl;
    cout << "QL result: " << l * ql_b << endl;
    cout << endl;

    cout << "Hamiltonian product of a*b:" << endl;
    cout << "QF result: " << qf_a * qf_b << endl;
    cout << "QD result: " << qd_a * qd_b << endl;
    cout << "QL result: " << ql_a * ql_b << endl;
    cout << endl;

    cout << "Hamiltonian product of b*a:" << endl;
    cout << "QF result: " << qf_b * qf_a << endl;
    cout << "QD result: " << qd_b * qd_a << endl;
    cout << "QL result: " << ql_b * ql_a << endl;
    cout << endl;

    cout << "Conjugate of a:" << endl;
    cout << "QF result: " << qf_a.conjugate() << endl;
    cout << "QD result: " << qd_a.conjugate() << endl;
    cout << "QL result: " << ql_a.conjugate() << endl;
    cout << endl;

    cout << "Conjugate of b:" << endl;
    cout << "QF result: " << qf_b.conjugate() << endl;
    cout << "QD result: " << qd_b.conjugate() << endl;
    cout << "QL result: " << ql_b.conjugate() << endl;
    cout << endl;

    cout << "Norm of a:" << endl;
    cout << "QF result: " << std::sqrt(qf_a.norm_squared()) << endl;
    cout << "QD result: " << std::sqrt(qd_a.norm_squared()) << endl;
    cout << "QL result: " << std::sqrt(ql_a.norm_squared()) << endl;
    cout << endl;

    cout << "Norm of b:" << endl;
    cout << "QF result: " << std::sqrt(qf_b.norm_squared()) << endl;
    cout << "QD result: " << std::sqrt(qd_b.norm_squared()) << endl;
    cout << "QL result: " << std::sqrt(ql_b.norm_squared()) << endl;
    cout << endl;

    cout << "Inverse of a:" << endl;
    try {
        cout << "QF result: " << qf_a.inverse() << endl;
        cout << "QD result: " << qd_a.inverse() << endl;
        cout << "QL result: " << ql_a.inverse() << endl;
    } catch (const std::domain_error& e) {
        cout << "Error: " << e.what() << endl;
    }
    cout << endl;

    cout << "Inverse of b:" << endl;
    try {
        cout << "QF result: " << qf_b.inverse() << endl;
        cout << "QD result: " << qd_b.inverse() << endl;
        cout << "QL result: " << ql_b.inverse() << endl;
    } catch (const std::domain_error& e) {
        cout << "Error: " << e.what() << endl;
    }
    cout << endl;

    cout << "Product of a and its inverse (should be identity):" << endl;
    try {
        cout << "QF result: " << qf_a * qf_a.inverse() << endl;
        cout << "QD result: " << qd_a * qd_a.inverse() << endl;
        cout << "QL result: " << ql_a * ql_a.inverse() << endl;
    } catch (const std::domain_error& e) {
        cout << "Error: " << e.what() << endl;
    }
    cout << endl;

    cout << "Product of b and its inverse (should be identity):" << endl;
    try {
        cout << "QF result: " << qf_b * qf_b.inverse() << endl;
        cout << "QD result: " << qd_b * qd_b.inverse() << endl;
        cout << "QL result: " << ql_b * ql_b.inverse() << endl;
    } catch (const std::domain_error& e) {
        cout << "Error: " << e.what() << endl;
    }
    cout << endl;

    assert(approximately_equal((qf_a * qf_a.inverse()), QF::one));
    assert(approximately_equal((qd_b.inverse() * qd_b), QD::one));
    assert(approximately_equal((ql_b.inverse() * ql_b), (ql_b * ql_b.inverse())));

    return 0;
}