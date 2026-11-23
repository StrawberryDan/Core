#pragma once


#include "Strawberry/Core/Math/Geometry/MTV.hpp"
#include "Strawberry/Core/Math/Geometry/Shape.hpp"
#include "Strawberry/Core/Math/Matrix.hpp"
#include "Strawberry/Core/Math/Transformations.hpp"
#include "Strawberry/Core/Math/Vector.hpp"
#include "Strawberry/Core/Types/Optional.hpp"
#include <algorithm>


namespace Strawberry::Core::Math::Geometry
{
	template <typename T>
	class ConvexPolygon;

	template <typename T, unsigned int D>
	class AABB
		: public Shape
	{
	public:
		static AABB FromOriginAndExtent(const Vector<T, D>& origin, const Vector<T, D>& extent)
		{
			return AABB(origin, origin + extent);
		}

		static AABB FromCenterAndExtent(const Vector<T, D>& center, const Vector<T, D>& extent)
		{
			return AABB(center - 0.5 * extent, center + 0.5 * extent);
		}

		AABB(const Vector<T, D>& min, const Vector<T, D>& max)
			: mMin(min)
			, mMax(max)
		{}


		AABB() = default;


		const auto&  Min() const { return mMin; }
		const auto&  Max() const { return mMax; }
		auto        Size() const { Assert(IsNormal()); return Max() - Min(); }
		auto        Center() const { return (Min() + Max()).Piecewise(std::divides{}, 2); }
		auto        Span() const { Assert(IsNormal()); return Max() - Min();}

		std::vector<Vector<T, D>> Corners() const
		{
			size_t c = 1 << D;

			std::vector<Vector<T, D>> corners;
			corners.reserve(c);

			for (size_t i = 0; i < c; i++)
			{
				auto& corner = corners.emplace_back(mMin);
				for (size_t d = 0; d < D; d++)
				{
					if (i & 1 << d)
					{
						corner[d] = mMax[d];
					}
				}
			}

			return corners;
		}


		constexpr T Width(unsigned int d) const noexcept
		{
			Assert(IsNormal());
			return mMax[d] - mMin[d];
		}


		AABB Inset(T distance) const
		{
			AABB copy = *this;
			for (unsigned int i = 0; i < D; i++)
			{
				copy.mMin[i] += distance;
				copy.mMax[i] -= distance;
			}
			return copy;
		}


		void SetMin(const Vector<T, D>& min) noexcept { mMin = min; Assert(IsNormal()); }
		void SetMax(const Vector<T, D>& max) noexcept { mMax = max; Assert(IsNormal());  }


		[[nodiscard]] bool IsNormal() const
		{
			for (unsigned int i = 0; i < D; i++)
			{
				if (mMin[i] > mMax[i])
				{
					return false;
				}
			}
			return true;
		}


		void Normalise()
		{
			for (int i = 0; i < D; i++)
			{
				if (mMin[i] > mMax[i]) [[unlikely]] std::swap(mMin[i], mMax[i]);
			}
		}


		bool Contains(const Vector<T, D>& point) const noexcept
		{
			for (unsigned int i = 0; i < D; i++)
			{
				if (point[i] < mMin[i] || point[i] > mMax[i])
				{
					return false;
				}
			}

			return true;
		}


		Vector<T, D> Clamp(const Vector<T, D>& v) const
		{
			Vector<T, D> result = v;
			for (unsigned int i = 0; i < D; i++)
			{
				result[i] = std::clamp(v[i], mMin[i], mMax[i]);
			}
			return result;
		}


		/// Returns the edges of the AABB as line segments in CCW order,
		/// starting from the bottom left.
		ConvexPolygon<T> AsPolygon() const noexcept
		{
			Assert(IsNormal());
			return ConvexPolygon<T>(
				mMin,
				Vector{mMax[0], mMin[1]},
				mMax,
				Vector(mMin[0], mMax[1])
			);
		}


	private:
		Vector<T, D> mMin;
		Vector<T, D> mMax;
	};


    template <typename T, unsigned int D>
    struct Translation<AABB<T, D>>
    {
        Translation(auto&& x)
            : parameter(std::forward<decltype(x)>(x))
        {}


        AABB<T, D> operator()(const AABB<T, D>& x) const
        {
            return AABB<T, D>(x.Min() + parameter, x.Max() + parameter);
        }


        Vector<T, D> parameter;
    };


    template <typename T> requires std::floating_point<T>
    struct Rotation<AABB<T, 2>>
    {
        Rotation(auto&& x)
            : parameter(std::forward<decltype(x)>(x))
        {}


        AABB<T, 2> operator()(const AABB<T, 2>& x) const
        {
            Matrix<T, 2> rotMat = Rotate2D<T>(parameter);

            return AABB<T, 2>(rotMat * x.Min(), rotMat * x.Max());
        }


        double parameter;
    };


    template <typename T, unsigned int D>
    struct Scale<AABB<T, D>>
    {
        Scale(auto&& x)
            : parameter(std::forward<decltype(x)>(x))
        {}


        AABB<T, D> operator()(const AABB<T, D>& x) const
        {
            Matrix<T, D> scaleMat = Scale(parameter);

            return AABB<T, D>(scaleMat * x.Min(), scaleMat * x.Max());
        }


        Vector<T, D> parameter;
    };


	template <typename T, unsigned int D>
	struct IntersectionTest<AABB<T, D>, AABB<T, D>>
	{
		struct Data
		{
			AABB<T, D> a;
			AABB<T, D> b;
			AABB<T, D> overlap;
			AABB<T, D> minkowskiDifference;
		};

		using Result = Optional<Data>;

		constexpr Result operator()(const AABB<T, D>& a, const AABB<T, D>& b) noexcept
		{
			Assert(a.IsNormal());
			Assert(b.IsNormal());

			AABB<T, D> minkowskiDifference(
				a.Min() - b.Max(),
				a.Max() - b.Min());


			if (!minkowskiDifference.Contains(Vector<T, D>()))
			{
				return NullOpt;
			}


			AABB<T, D> overlap(
				a.Min().Piecewise([] (T a, T b) { return (a > b) ? a : b; }, b.Min()),
				a.Max().Piecewise([] (T a, T b) { return (a < b) ? a : b; }, b.Max()));



			Data data
			{
				.a = a,
				.b = b,
				.overlap = overlap,
				.minkowskiDifference = minkowskiDifference,
			};

			return data;
		}
	};


	template <typename T, unsigned int D>
	struct MTV<AABB<T, D>, AABB<T, D>>
	{
		using Result = Vector<T, D>;


		Result operator()(const AABB<T, D>& a, const AABB<T, D>& b) noexcept
		{
			auto overlap = a.Intersection(b)->overlap;
			unsigned int minimumAxis = 0;
			unsigned int minumumOverlap = std::numeric_limits<unsigned int>::max();

			for (int i = 0; i < D; i++)
			{
				if (minumumOverlap > overlap.Width(i))
				{
					minimumAxis = i;
					minumumOverlap = overlap.Width(i);
				}
			}

			Vector<T, D> MTV;

			double centerDist = b.Center()[minimumAxis] - a.Center()[minimumAxis];
			MTV[minimumAxis] = minumumOverlap;
			if (centerDist < 0.0) MTV[minimumAxis] = -1 * MTV[minimumAxis];
			return MTV;
		}
	};
}
