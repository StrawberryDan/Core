#pragma once


//======================================================================================================================
//  Includes
//----------------------------------------------------------------------------------------------------------------------
// Strawberry Core
#include "Strawberry/Core/Assert.hpp"
#include "Strawberry/Core/Types/NullValue.hpp"
// Standard Library
#include <concepts>


namespace Strawberry::Core
{
    //======================================================================================================================
    //  Pre-declare Optional
    //----------------------------------------------------------------------------------------------------------------------
    template <typename T>
    class Optional;


    //======================================================================================================================
    //  Type Deduction Guide
    //----------------------------------------------------------------------------------------------------------------------
    template <typename T>
    Optional(T) -> Optional<std::decay_t<T>>;


    //======================================================================================================================
    //  IsOptional Type Trait
    //----------------------------------------------------------------------------------------------------------------------
    template <typename T>
    struct IsOptional_v
        : std::false_type
    {
    };


    template <typename T>
    struct IsOptional_v<Optional<T>>
        : std::true_type
    {
    };


    template <typename T>
    concept IsOptional = IsOptional_v<T>::value;


    //======================================================================================================================
    //  NullOpt type
    //----------------------------------------------------------------------------------------------------------------------
    class NullOpt_t
    {};


    static const NullOpt_t NullOpt = NullOpt_t{};


    template <typename T>
    class OptionalCommon
    {
    public:
        using Inner = T;


        auto& operator=(this auto&& self, NullOpt_t) noexcept
        {
            self.Reset();
            return self;
        }


        decltype(auto) operator*(this auto&& self)
        {
            Assert(self.HasValue());
            return std::forward<decltype(self)>(self).Value();
        }


        decltype(auto) operator->(this auto&& self)
        {
            Assert(self.HasValue());
            return std::addressof(std::forward<decltype(self)>(self).Value());
        }


        T Unwrap(this auto&& self)
        {
            Assert(self.HasValue());
            T value = std::move(std::forward<decltype(self)>(self).Value());
            self.Reset();
            return value;
        }


        T UnwrapOr(this auto&& self, std::convertible_to<T> auto&& value)
        {
            if (self.HasValue()) return self.Unwrap();
            else return static_cast<T>(std::forward<decltype(value)>(value));
        }


        T Expect(this auto&& self, [[maybe_unused]] const std::string& message)
        {
#ifdef STRAWBERRY_DEBUG
            if (!self.HasValue()) [[unlikely]]
            {
                Logging::Error("Optional Expect failed: {}", message);
            }
#endif
            return self.Unwrap();
        }


        const T& ValueOr(this auto const& self, const T& value)
        {
            if (self.HasValue())
            {
                return self.Value();
            }
            return value;
        }


        explicit operator bool(this auto&& self)
        {
            return self.HasValue();
        }


        template <std::constructible_from<const T&> T2>
        Optional<T2> Cast(this auto const& self)
        {
            if (self.HasValue())
            {
                return Optional<T2>(self.Value());
            }

            return NullOpt;
        }


        template <std::constructible_from<T&&> T2>
        Optional<T2> Cast(this auto const& self)
        {
            if (self.HasValue())
            {
                return Optional<T2>(self.Unwrap());
            }

            return NullOpt;
        }


        //======================================================================================================================
        //  Monadic Operations
        //----------------------------------------------------------------------------------------------------------------------
        template <typename F>
        Optional<std::invoke_result_t<F, T&&>> Map(this auto&& self, F&& functor)
        {
            if constexpr (std::is_const_v<std::remove_reference_t<decltype(self)>> || std::is_lvalue_reference_v<decltype(self)>)
            {
                return std::forward<decltype(self)>(self).HasValue()
                       ? Optional<std::invoke_result_t<F, const T&>>(
                                std::invoke(
                                    std::forward<F>(functor),
                                    std::forward<decltype(self)>(self).Value()))
                       : Optional<std::invoke_result_t<F, T&&>>(NullOpt);
            }
            else
            {
                return std::forward<decltype(self)>(self).HasValue()
                       ? Optional<std::invoke_result_t<F, T&&>>(
                               std::invoke(
                                   std::forward<F>(functor),
                                   std::forward<decltype(self)>(self).Unwrap()))
                       : Optional<std::invoke_result_t<F, T&&>>(NullOpt);
            }
        }


        template <std::invocable<T&&> F> requires IsOptional<std::invoke_result_t<F, T&&>>
        std::invoke_result_t<F, T&&> AndThen(this auto&& self, F&& functor)
        {
            return self.Map(std::forward<F>(functor)).Flatten();
        }

        auto Flatten(this auto&& self) requires (IsOptional<T>)
        {
            return self.HasValue() ? self.Unwrap() : NullOpt;
        }


        auto AsPtr(this auto&& self)
        {
            return self.HasValue() ? Optional(&self.Value()) : NullOpt;
        }


        auto Deref(this auto&& self) requires requires { *self.Value(); }
        {
            return self.HasValue() ? Optional(*self.Value()) : NullOpt;
        }


        auto& Ref(this auto&& self)
        {
            Assert(self.HasValue());
            return self.Value();
        }
    };


    //======================================================================================================================
    //  Base Optional Class
    //----------------------------------------------------------------------------------------------------------------------
    template <typename T>
    class [[nodiscard]] Optional
        : public OptionalCommon<T>
    {
    public:
        //======================================================================================================================
        //  Construction, Destruction and Assignment
        //----------------------------------------------------------------------------------------------------------------------
        // Disable uninitialized warning since this is on purpose.
        // ReSharper disable once CppPossiblyUninitializedMember
        Optional()
            : mHasValue(false)
        {}


        Optional(NullOpt_t)
            : Optional()
        {
        }


        template <typename Arg>
        Optional(Arg&& arg) requires (std::constructible_from<T, Arg>)
            : mHasValue(true)
            , mPayload(std::forward<Arg>(arg))
        {}


        Optional(const Optional& rhs) requires(std::is_copy_constructible_v<T>)
            : mHasValue(rhs.mHasValue)
        {
            if (rhs)
            {
                std::construct_at(&mPayload, rhs.Value());
            }
        }


        Optional(Optional&& rhs) noexcept requires(std::is_move_constructible_v<T>)
            : mHasValue(false)
        {
            if (rhs.HasValue())
            {
                mHasValue = true;
                std::construct_at(&mPayload, std::move(rhs.Unwrap()));
            }
        }


        template <typename T2>
        Optional& operator=(T2&& t2)
        {
            if constexpr (IsOptional<std::decay_t<T2>>)
            {
                if (t2.HasValue())
                {
                    if (requires { mPayload = t2.Unwrap(); } && HasValue())
                    {
                        mPayload = t2.Unwrap();
                    }
                    else if (requires { mPayload = t2.Value(); } && HasValue())
                    {
                        mPayload = t2.Value();
                    }
                    else
                    {
                        Emplace(t2.Value());
                    }
                }
                else
                {
                    Reset();
                }
            }
            else
            {
                if (requires { mPayload = std::forward<T2>(t2); } && HasValue())
                {
                    mPayload = std::forward<T2>(t2);
                }
                else
                {
                    Emplace(std::forward<T2>(t2));
                }
            }

            return *this;
        }


        Optional& operator=(const Optional& rhs)
            requires (std::is_copy_constructible_v<T> || std::is_copy_assignable_v<T>)
        {
            if constexpr (std::is_copy_assignable_v<T>)
            {
                if (rhs.HasValue())
                {
                    if (HasValue())
                    {
                        mPayload = rhs.Value();
                    }
                    else
                    {
                        Emplace(rhs.Value());
                    }
                }
            }
            else if constexpr (std::is_copy_constructible_v<T>)
            {
                Emplace(rhs.Value());
            }

            return *this;
        }


        Optional& operator=(Optional&& rhs) noexcept
            requires (std::is_move_constructible_v<T> || std::is_move_assignable_v<T>)
        {
            if constexpr (std::is_move_assignable_v<T>)
            {
                if (rhs.HasValue())
                {
                    if (HasValue())
                    {
                        mPayload = std::move(rhs.Unwrap());
                    }
                    else
                    {
                        Emplace(std::move(rhs.Unwrap()));
                    }
                }
            }
            else if constexpr (std::is_move_constructible_v<T>)
            {
                Emplace(std::move(rhs.Unwrap()));
            }

            return *this;
        }


        ~Optional()
        {
            if (mHasValue)
            {
                mHasValue = false;
                std::destroy_at(&mPayload);
            }
        }


        //======================================================================================================================
        //  State Modification
        //----------------------------------------------------------------------------------------------------------------------
        template <typename... Args>
        void Emplace(Args&&... args)
        {
            if (mHasValue)
            {
                std::destroy_at(&mPayload);
            }

            mHasValue = true;
            std::construct_at(&mPayload, std::forward<Args>(args)...);
        }


        void Reset()
        {
            if (mHasValue)
            {
                std::destroy_at(&mPayload);
                mHasValue = false;
            }
        }


        [[nodiscard]] bool HasValue() const
        {
            return mHasValue;
        }


        //======================================================================================================================
        //  Value Access
        //----------------------------------------------------------------------------------------------------------------------
        T& Value()
        {
            Assert(HasValue());
            return mPayload;
        }


        const T& Value() const
        {
            Assert(HasValue());
            return mPayload;
        }


    private:
        bool mHasValue;

        union
        {
            T mPayload;
        };
    };


    template <typename T, T Null>
    class Optional<NullableValue<T, Null>>
        : public OptionalCommon<T>
    {
    public:
        Optional() = default;


        Optional(NullOpt_t)
            : Optional()
        {}


        Optional(T value)
            : mValue(value)
        {}


        Optional(const Optional& rhs)
            : mValue(rhs.mValue)
        {}


        Optional(Optional&& rhs) noexcept
            : mValue(std::exchange(rhs.mValue, Null))
        {}


        Optional& operator=(T value)
        {
            mValue = value;
            return *this;
        }


        Optional& operator=(const Optional& rhs)
        {
            mValue = rhs.mValue;
            return *this;
        }


        Optional& operator=(Optional&& rhs) noexcept
        {
            mValue = std::exchange(rhs.mValue, Null);
            return *this;
        }


        bool HasValue() const noexcept
        {
            return mValue != Null;
        }


        T& Value()
        {
            Assert(HasValue());
            return mValue;
        }


        const T& Value() const
        {
            Assert(HasValue());
            return mValue;
        }


        void Reset()
        {
            mValue = Null;
        }


    private:
        T mValue = Null;
    };


    template <typename T> requires std::is_pointer_v<T>
    class Optional<T>
        : public Optional<NullableValue<T, nullptr>>
    {
        using Optional<NullableValue<T, nullptr>>::Optional;
    };


    template <typename T, typename R>
    bool operator==(const Optional<T>& t, const Optional<R>& r)
    {
        if (t.HasValue() && r.HasValue())
        {
            return t.Value() == r.Value();
        }

        return t.HasValue() == r.HasValue();
    }


    template <typename T, typename R> requires (!IsOptional<R>)
    bool operator==(const Optional<T>& t, const R& r)
    {
        if (t.HasValue())
        {
            return t.Value() == r;
        }

        return false;
    }


    template <typename T, typename R> requires (!IsOptional<R>)
    bool operator==(const R& r, const Optional<T>& t)
    {
        if (t.HasValue())
        {
            return r == t.Value();
        }

        return false;
    }


    template <typename T, typename R>
    bool operator!=(const Optional<T>& t, const Optional<R>& r)
    {
        if (t.HasValue() && r.HasValue())
        {
            return t.Value() != r.Value();
        }

        return t.HasValue() != r.HasValue();
    }


    template <typename T, typename R> requires (!IsOptional<R>)
    bool operator!=(const Optional<T>& t, const R& r)
    {
        if (t.HasValue())
        {
            return t.Value() != r;
        }

        return true;
    }


    template <typename T, typename R> requires (!IsOptional<R>)
    bool operator!=(const R& r, const Optional<T>& t)
    {
        if (t.HasValue())
        {
            return r != t.Value();
        }

        return true;
    }


    template <typename T, typename R>
    bool operator<(const Optional<T>& t, const R& r)
    {
        if constexpr (IsOptional<R>)
        {
            if (t.HasValue() && r.HasValue())
            {
                return t.Value() < r.Value();
            }

            if (t.HasValue())
            {
                return false;
            }

            if (r.HasValue())
            {
                return true;
            }

            return false;
        }
        else
        {
            return t.HasValue() ? t.Value() < r : true;
        }
    }

    template <typename T, typename R>
    bool operator<=(const Optional<T>& t, const R& r)
    {
        if constexpr (IsOptional<R>)
        {
            if (t.HasValue() && r.HasValue())
            {
                return t.Value() <= r.Value();
            }

            if (t.HasValue())
            {
                return false;
            }

            if (r.HasValue())
            {
                return true;
            }

            return true;
        }
        else
        {
            return t.HasValue() ? t.Value <= r : true;
        }
    }

    template <typename T, typename R>
    bool operator>(const Optional<T>& t, const R& r)
    {
        if constexpr (IsOptional<R>)
        {
            if (t.HasValue() && r.HasValue())
            {
                return t.Value() > r.Value();
            }

            if (t.HasValue())
            {
                return true;
            }

            if (r.HasValue())
            {
                return false;
            }

            return false;
        }
        else
        {
            return t.HasValue() ? t.Value() > r : true;
        }
    }

    template <typename T, typename R>
    bool operator>=(const Optional<T>& t, const R& r)
    {
        if constexpr (IsOptional<R>)
        {
            if (t.HasValue() && r.HasValue())
            {
                return t.Value() >= r.Value();
            }

            if (t.HasValue())
            {
                return true;
            }

            if (r.HasValue())
            {
                return false;
            }

            return true;
        }
        else
        {
            return t.HasValue() ? t.Value <= r : true;
        }
    }
} // namespace Strawberry::Core
