#pragma once
//======================================================================================================================
//  Includes
//----------------------------------------------------------------------------------------------------------------------
#include <concepts>
#include <limits>


//======================================================================================================================
//  Class Declaration
//----------------------------------------------------------------------------------------------------------------------
namespace Strawberry::Core
{
    template <typename T, T Null>
    class NullableValue
    {};


	template<std::integral T, T Null>
	class NullableValue<T, Null>
	{
	public:
		using Inner = T;


		static constexpr T NULL_VALUE = Null;


		NullableValue() = default;


		NullableValue(T value)
			: mValue(value) {}


		explicit operator bool() const noexcept
		{
			return mValue != Null;
		}


		operator T() const noexcept
		{
			return mValue;
		}


		NullableValue& operator++()
		{
			return mValue++;
		}


		NullableValue& operator++(int)
		{
			return ++mValue;
		}


		NullableValue& operator--()
		{
			return mValue--;
		}


		NullableValue& operator--(int)
		{
			return --mValue;
		}


	private:
		T mValue = Null;
	};


	template<std::integral T>
	using NonZero = NullableValue<T, T{0}>;


	template<std::integral T>
	using NonMax = NullableValue<T, std::numeric_limits<T>::max()>;
}
