#pragma once


namespace Strawberry::Core::Math::Geometry
{
    template <typename A, typename B>
    struct MTV;

    template <typename A, typename B> requires requires { sizeof(MTV<B, A>); }
	struct MTV<A, B>
	{
		using Result = MTV<B, A>::Result;

		constexpr Result operator()(const A& a, const B& b) const noexcept
		{
			return -1 * MTV<B, A>(b, a);
		}
	};
};
