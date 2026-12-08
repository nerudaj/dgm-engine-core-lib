#pragma once

template<class T, class Parameter>
class BrandedType
{
public:
    BrandedType() : value(T {}) {}

    explicit constexpr BrandedType(const T& value) : value(value) {}

    explicit constexpr BrandedType(T&& value) : value(std::move(value)) {}

#ifdef ANDROID
    constexpr const T& get() const noexcept
    {
        return value;
    }

    constexpr T& get() noexcept
    {
        return value;
    }
#else
    constexpr auto&& get(this auto&& self) noexcept
    {
        return self.value;
    }
#endif

private:
    T value;
};
