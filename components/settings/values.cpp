#include "values.hpp"

#include <stdexcept>

namespace Settings
{
    std::unique_ptr<Index> StaticValues::sIndex;
    std::unique_ptr<Values> StaticValues::sDefaultValues;
    std::unique_ptr<Values> StaticValues::sValues;

    void StaticValues::initDefaults()
    {
        if (sDefaultValues != nullptr)
            throw std::logic_error("Default settings are already initialized");
        sIndex = std::make_unique<Index>();
        sDefaultValues = std::make_unique<Values>(*sIndex);
    }

    void StaticValues::init()
    {
        if (sDefaultValues == nullptr)
            throw std::logic_error("Default settings are not initialized");
        sValues = std::make_unique<Values>(std::move(*sDefaultValues));
    }

    namespace
    {
        template <class T>
        bool refreshAs(Index& index, std::string_view category, std::string_view name)
        {
            SettingValue<T>* value = nullptr;
            try
            {
                value = index.find<T>(category, name);
            }
            catch (const std::invalid_argument&)
            {
                return false; // a setting of another type
            }
            if (value == nullptr)
                return false;
            value->set(Manager::get<T>(name, category));
            return true;
        }
    }

    bool Values::mpRefresh(std::string_view category, std::string_view name)
    {
        return refreshAs<bool>(mIndex, category, name) || refreshAs<int>(mIndex, category, name)
            || refreshAs<float>(mIndex, category, name) || refreshAs<double>(mIndex, category, name)
            || refreshAs<std::string>(mIndex, category, name);
    }

    void StaticValues::clear()
    {
        sValues = nullptr;
        sDefaultValues = nullptr;
        sIndex = nullptr;
    }
}
