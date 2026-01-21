#pragma once

#include <map>
#include <memory>

namespace chess
{

// Политика по умолчанию: при неизвестном идентификаторе вернуть nullptr.
template <typename AbstractProduct, class IdentifierType>
class DefaultFactoryError
{
protected:
    std::unique_ptr<AbstractProduct> onUnknownType(const IdentifierType&) const
    {
        return nullptr;
    }
};

// Обобщённая фабрика (по мотивам шаблона из задания).
template <
    class AbstractProduct,
    class IdentifierType,
    class ProductCreator = AbstractProduct* (*)(),
    template <typename, class> class FactoryErrorPolicy = DefaultFactoryError>
class Factory : private FactoryErrorPolicy<AbstractProduct, IdentifierType>
{
public:
    using Creator = ProductCreator;
    using ErrorPolicy = FactoryErrorPolicy<AbstractProduct, IdentifierType>;

    bool registerCreator(const IdentifierType& id, Creator creator)
    {
        return m_creators.emplace(id, std::move(creator)).second;
    }

    bool unregisterCreator(const IdentifierType& id)
    {
        return m_creators.erase(id) > 0;
    }

    std::unique_ptr<AbstractProduct> create(const IdentifierType& id) const
    {
        auto it = m_creators.find(id);
        if (it == m_creators.end())
        {
            return ErrorPolicy::onUnknownType(id);
        }

        AbstractProduct* raw = it->second ? it->second() : nullptr;
        return std::unique_ptr<AbstractProduct>(raw);
    }

private:
    std::map<IdentifierType, Creator> m_creators;
};

} // namespace chess







