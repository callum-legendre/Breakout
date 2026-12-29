#ifndef GAMEOBJECT_H
#define GAMEOBJECT_H

struct Vector2;
class Component;
class Script;

#include <unordered_map>
#include <typeindex>
#include <memory>
#include <functional>
#include <string>
#include <utility>
#include <SDL3/SDL.h>

// enum ObjectType {PADDLE, BRICK, BALL};

class GameObject
{
    public:
    GameObject(SDL_FRect transform);
    ~GameObject();

    // -- transform methods --
        // in this game it makes sense for each object to have an inherent position associated with it
        // which is why all of this in the base gameobject and not a transform component.
        // for the ease of scripting, move operations will be done using vectors that are applied to the SDL rectangle
    SDL_FRect GetTransform() const;
    Vector2 GetPosition() const; // returns by value because the vector is constructed as needed (it isnt actually stored in the object, only the rectangle is)
    void SetPosition(Vector2 newPos);
    void MovePosition(Vector2 direction);

    void Destroy();
    bool GetAlive() const;
    // ObjectType GetType() const;

    // -- component functions --

    // non const get
    template <typename ComponentType> 
    ComponentType& GetComponent() {return static_cast<ComponentType&>(*mComponents.at(typeid(ComponentType)));}

    // const get
    template <typename ComponentType> 
    const ComponentType& GetComponent() const {return static_cast<ComponentType&>(*mComponents.at(typeid(ComponentType)));}

    
    template <typename ComponentType>
    bool HasComponent() const
    {
        return mComponents.contains(typeid(ComponentType));
    }

    // overwrites the index if there a component there already
    // this is intended, each object should only have one of any component, 
    // and the other functions are built on this assumption
    template <typename ComponentType, typename... Args>
    void AddComponent(Args&&... args)
    {
        mComponents[typeid(ComponentType)] = std::make_unique<ComponentType>(std::forward<Args>(args)...);
    }

    // -- script functions --
    template <typename ScriptType>
    ScriptType& GetScript()
    {
        return static_cast<ScriptType&>(*mScripts.at(typeid(ScriptType)));
    }

    template <typename ScriptType>
    bool HasScript() const
    {
        return mScripts.contains(typeid(ScriptType));
    }

    // overwrites the index if there a component there already
    // this is intended, each object should only have one of any script, 
    // and the other functions are built on this assumption
    template <typename ScriptType, typename... Args>
    void AddScript(Args&&... args)
    {
        mScripts[typeid(ScriptType)] = std::make_unique<ScriptType>(std::forward<Args>(args)...);
    }

    // a function to call the specified member function of each script attached to this object
    template <typename Function, typename... Args>
    void CallScripts(Function function, Args&... args)
    {
        for (const auto& [type, script] : mScripts){
            std::invoke(function, *script, args...);
        }
    }

    private:
    SDL_FRect mTransform;
    std::unordered_map<std::type_index, std::unique_ptr<Component>> mComponents;
    std::unordered_map<std::type_index, std::unique_ptr<Script>> mScripts; 
    bool mAlive = true;
};

#endif
