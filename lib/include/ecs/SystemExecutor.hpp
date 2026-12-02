#pragma once

#include "ecs/SystemInterface.hpp"
#include <SFML/System/Time.hpp>
#include <tuple>
#include <type_traits>

/*
struct SystemA
{
    void operator()(const GameEvent&) {}
    void update(float) {}
};

int main()
{
    auto&& executor = ecs::SystemExecutor{
        std::type_identity<GameEvent>{},
        std::type_identity<float>{},
        SystemA()
    };

    executor.update(1/60.f);
    std::visit(executor, event);
}
*/

namespace ecs
{
    /**
     * Executor for managing ECS Systems.
     *
     * Systems passed to the constructor are sequentially executed for each
     * update() call. Furthermore, the operator() forwards its parameter to each
     * system, so it can be used in std::visit calls.
     *
     * As for update, there are three stages of it.
     * First, a fixedUpdate() might be triggered (if enough time elapsed)
     *
     * Executor also manages the lifetime of the systems it holds.
     */
    template<SystemType... Systems>
    class [[nodiscard]] SystemExecutor final
    {
    public:
        /**
         * Constructs a SystemExecutor with a list of systems to manage and
         * execute.
         */
        constexpr SystemExecutor(Systems&&... args)
            : systems(std::forward<Systems>(args)...)
        {
            setFixedUpdateRate(30);
        }

    public:
        /**
         * Set rate at which fixed updates happen.
         *
         * Fixed updates accumulate delta time for each update()
         * call until the time limit hits. If delta time spikes for
         * any reason, fixedUpdate might even be executed multiple
         * times.
         *
         * Calling this function resets the internal timer.
         *
         * 30 FPS is the default;
         */
        void setFixedUpdateRate(const unsigned fps)
        {
            fixedUpdateLength = sf::seconds(1.f / fps);
            fixedUpdateAccumulator = sf::Time::Zero;
        }

    public:
        /**
         * Forwards the given event to all managed systems.
         */
        constexpr void operator()(const auto& event)
        {
            std::apply(
                [this, &event](auto&... systems)
                { (passEventToSystem(systems, event), ...); },
                systems);
        }

    public:
        /**
         * Updates all managed systems with the given delta time.
         */
        constexpr void update(const dgm::Time& dt)
        {
            fixedUpdateAccumulator += dt.getElapsed();
            while (fixedUpdateAccumulator > fixedUpdateLength)
            {
                std::apply(
                    [this, sdt = fixedUpdateLength](auto&... systems)
                    { (runFixedUpdate(systems, sdt), ...); },
                    systems);
                fixedUpdateAccumulator -= fixedUpdateLength;
            }

            std::apply(
                [&dt](auto&... systems) { (runUpdate(systems, dt), ...); },
                systems);

            std::apply(
                [&dt](auto&... systems) { (runLateUpdate(systems, dt), ...); },
                systems);
        }

        template<SystemType System>
        constexpr System& get() noexcept
        {
            return std::get<System>(systems);
        }

        template<SystemType System>
        constexpr const System& get() const noexcept
        {
            return std::get<System>(systems);
        }

    private:
        template<SystemType System>
        constexpr static void
        runFixedUpdate(System& system, const sf::Time& time)
        {
            if constexpr (IsFixedUpdateable<System>)
            {
                system.fixedUpdate(time);
            }
        }

        template<SystemType System>
        constexpr static void runUpdate(System& system, const dgm::Time& time)
        {
            if constexpr (IsUpdateable<System>)
            {
                system.update(time);
            }
        }

        template<SystemType System>
        constexpr static void
        runLateUpdate(System& system, const dgm::Time& time)
        {
            if constexpr (IsLateUpdateable<System>)
            {
                system.lateUpdate(time);
            }
        }

        template<SystemType System, class Event>
        constexpr static void
        passEventToSystem(System& system, const Event& event)
        {
            if constexpr (IsCallableWithEvent<System, Event>)
            {
                system(event);
            }
        }

    private:
        sf::Time fixedUpdateAccumulator = sf::Time::Zero;
        sf::Time fixedUpdateLength = sf::Time::Zero;
        std::tuple<Systems...> systems;
    };
} // namespace ecs
