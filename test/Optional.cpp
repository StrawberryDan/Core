#include "Strawberry/Core/Types/Optional.hpp"
#include "Strawberry/Core/Types/NullValue.hpp"


using namespace Strawberry::Core;


int main()
{
	Optional<int> a = 0;
	Optional<int> b = 1;
	Optional<int> c = 0;
	Optional<int> d = NullOpt;

	AssertEQ(a, 0);
	AssertEQ(b, 1);
	AssertNEQ(a, 1);
	AssertNEQ(b, 0);

	AssertNEQ(a, b);
	AssertEQ(a, c);
	AssertNEQ(a, d);

    Optional<int*> e;
    static_assert(sizeof(e) == sizeof(int*));

    Optional<NonZero<int>> f;
    static_assert(sizeof(f) == sizeof(int));
}
