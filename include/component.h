#ifndef COMPONENT_H
#define COMPONENT_H

class GameObject;

class Component
{
    public:
    Component(GameObject& parent) : mParent(parent) {}

    virtual ~Component() = default;

    const GameObject& GetParent() const
    {
        return mParent;
    }

    GameObject& GetParent()
    {
        return mParent;
    }

    protected:
    GameObject& mParent;
};

#endif
