#include <array>
#include <span>
#include <cstdint>
#include <type_traits>

namespace BitConverter {

    template <typename T>
    concept Basic = std::is_trivially_copyable_v<T>;
    
    template <Basic T>
    std::array<uint8_t, sizeof(T)> GetBytes(const T& value);

    template <Basic T>
    T FromBytes(std::span<const uint8_t> bytes, size_t startIndex = 0);

    template <Basic T>
    T ReverseBytes(const T& value);
    
    double DoubleFromUInt64(uint64_t value);
    uint64_t UInt64FromDouble(double value);

    float FloatFromUInt32(uint32_t value);
    uint32_t UInt32FromFloat(float value);

    int16_t Join(int8_t high, int8_t low);
    int32_t Join(int16_t high, int16_t low);
    int64_t Join(int32_t high, int32_t low);
    uint16_t Join(uint8_t high, uint8_t low);
    uint32_t Join(uint16_t high, uint16_t low);
    uint64_t Join(uint32_t high, uint32_t low);
    double Join(float high, float low);

    void Split(int16_t value, int8_t& high, int8_t& low);
    void Split(int32_t value, int16_t& high, int16_t& low);
    void Split(int64_t value, int32_t& high, int32_t& low);
    void Split(uint16_t value, uint8_t& high, uint8_t& low);
    void Split(uint32_t value, uint16_t& high, uint16_t& low);
    void Split(uint64_t value, uint32_t& high, uint32_t& low);
    void Split(double value, float& high, float& low);


    constexpr std::array<uint64_t, 64> bitMasks = []{
        std::array<uint64_t, 64> arr = {};
        for (size_t i = 0; i < arr.size(); ++i)
            arr[i] = uint64_t(1) << i;
        return arr;
    }();

    constexpr std::array<uint64_t, 8> byteMasks = []{
        std::array<uint64_t, 8> arr = {};
        for (size_t i = 0; i < arr.size(); ++i)
            arr[i] = uint64_t(0xFF) << (i * 8);
        return arr;
    }();

}