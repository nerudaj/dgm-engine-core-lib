#pragma once

#include <DGM/classes/Time.hpp>
#include <utility>

namespace ecs
{

    template<class System, class Event>
    concept IsCallableWithEvent = requires(System&& object, const Event& e) {
        { object(e) };
    };

    template<class System>
    concept IsFixedUpdateable = requires(System&& object, const dgm::Time& dt) {
        { object.fixedUpdate(dt) };
    };

    template<class System>
    concept IsUpdateable = requires(System&& object, const dgm::Time& dt) {
        { object.update(dt) };
    };

    template<class System>
    concept IsLateUpdateable = requires(System&& object, const dgm::Time& dt) {
        { object.lateUpdate(dt) };
    };

    /**
     * Static-type inheritance interface for ECS System objects.
     */
    template<class System>
    concept SystemType = std::is_move_constructible_v<System>
                         && (IsFixedUpdateable<System> || IsUpdateable<System>
                             || IsLateUpdateable<System>);

    /**
     * Dynamic-type inheritance interface for ECS System objects.
     */
    template<class TimeType>
    class SystemInterface
    {
    public:
        virtual ~SystemInterface() = default;

    public:
        virtual void fixedUpdate(const sf::Time& dt) {};

        virtual void update(const dgm::Time& dt) {};

        virtual void lateUpdate(const dgm::Time& dt) {};
    };

} // namespace ecs
