#include "hurtip/libraries/string.hpp"
#include "hurtip/numeric.hpp"

#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <stdexcept>
#include <utility>
#include <vector>
#include <algorithm>

namespace hurtip
{
    void registerArrayLibrary(Interpreter &interpreter)
    {
        Interpreter::NativeFunctionRegistry functions;

        functions.emplace(
            "push",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 2)
                {
                    throw std::runtime_error("Function 'push' expects exactly 2 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);
                const RuntimeValue &value = arguments[1];

                if (!array || !*array)
                {
                    throw std::runtime_error("Function 'push' expects array argument and a value to push");
                }

                (*array)->elements.push_back(value);

                //return "Por que tu tá tentando receber o valor de um 'push'? O 'push' não retorna nada mano";
            });

        functions.emplace(
            "pop",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error("Function 'pop' expects exactly 1 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);

                if (!array || !*array)
                {
                    throw std::runtime_error("Function 'push' expects array argument");
                }

                if ((*array)->elements.empty())
                {
                    throw std::runtime_error("Cannot pop from an empty array");
                }

                RuntimeValue value = (*array)->elements.back();
                (*array)->elements.pop_back();

                //return "Por que tu tá tentando receber o valor de um 'pop'? O 'pop' não retorna nada mano";
            });

        functions.emplace(
            "shift",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error("Function 'shift' expects exactly 1 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);

                if (!array || !*array)
                {
                    throw std::runtime_error("Function 'shift' expects array argument");
                }

                if ((*array)->elements.empty())
                {
                    throw std::runtime_error("Cannot shift from an empty array");
                }

                RuntimeValue value = (*array)->elements.front();
                (*array)->elements.erase((*array)->elements.begin());

                //return "Por que tu tá tentando receber o valor de um 'shift'? O 'shift' não retorna nada mano";
            });

        functions.emplace(
            "unshift",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 2)
                {
                    throw std::runtime_error("Function 'unshift' expects exactly 2 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);

                if (!array || !*array)
                {
                    throw std::runtime_error("Function 'unshift' expects array argument");
                }

                (*array)->elements.insert(
                    (*array)->elements.begin(),
                    arguments[1]);

                //return "Por que tu tá tentando receber o valor de um 'unshift'? O 'unshift' não retorna nada mano";
            });

        functions.emplace(
            "contains",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 2)
                {
                    throw std::runtime_error("Function 'contains' expects exactly 2 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);

                if (!array || !*array)
                {
                    throw std::runtime_error("Function 'contains' expects array argument");
                }

                const auto &elements = (*array)->elements;

                return std::find(elements.begin(), elements.end(), arguments[1]) != elements.end();
            });

        functions.emplace(
            "indexOf",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 2)
                {
                    throw std::runtime_error("Function 'indexOf' expects exactly 2 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);

                if (!array || !*array)
                {
                    throw std::runtime_error("Function 'indexOf' expects array argument");
                }

                const auto &elements = (*array)->elements;

                auto it = std::find(elements.begin(), elements.end(), arguments[1]);

                if (it == elements.end())
                {
                    return -1.0;
                }

                return static_cast<double>(std::distance(elements.begin(), it));
            });

        functions.emplace(
            "lastIndexOf",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 2)
                {
                    throw std::runtime_error("Function 'lastIndexOf' expects exactly 2 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);

                if (!array || !*array)
                {
                    throw std::runtime_error("Function 'lastIndexOf' expects array argument");
                }

                const auto &elements = (*array)->elements;

                auto it = std::find(elements.rbegin(), elements.rend(), arguments[1]);

                if (it == elements.rend())
                {
                    return -1.0;
                }

                return static_cast<double>(
                    std::distance(elements.begin(), it.base()) - 1);
            });

        functions.emplace(
            "reverse",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 1)
                {
                    throw std::runtime_error("Function 'reverse' expects exactly 1 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);

                if (!array || !*array)
                {
                    throw std::runtime_error("Function 'reverse' expects array argument");
                }

                auto result = std::make_shared<ArrayValue>();

                result->elements = (*array)->elements;

                std::reverse(
                    result->elements.begin(),
                    result->elements.end());

                return result;
            });

        functions.emplace(
            "count",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 2)
                {
                    throw std::runtime_error("Function 'count' expects exactly 2 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);

                if (!array || !*array)
                {
                    throw std::runtime_error("Function 'count' expects array argument");
                }

                const auto &elements = (*array)->elements;

                return static_cast<double>(
                    std::count(elements.begin(), elements.end(), arguments[1]));
            });

            functions.emplace(
                "concat",
                [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
                {
                    if (arguments.size() != 2)
                    {
                        throw std::runtime_error("Function 'concat' expects exactly 2 arguments");
                    }

                    const auto *array1 = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);
                    const auto *array2 = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[1]);

                    if (!array1 || !*array1 || !array2 || !*array2)
                    {
                        throw std::runtime_error("Function 'concat' expects two array arguments");
                    }

                    auto result = std::make_shared<ArrayValue>();

                    result->elements = (*array1)->elements;

                    result->elements.insert(
                        result->elements.end(),
                        (*array2)->elements.begin(),
                        (*array2)->elements.end());

                    return result;
                });

            functions.emplace(
                "copy",
                [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
                {
                    if (arguments.size() != 1)
                    {
                        throw std::runtime_error("Function 'copy' expects exactly 1 arguments");
                    }

                    const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);

                    if (!array || !*array)
                    {
                        throw std::runtime_error("Function 'copy' expects array argument");
                    }

                    auto result = std::make_shared<ArrayValue>();

                    result->elements = (*array)->elements;

                    return result;
                });

        functions.emplace(
            "insertImut",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 3)
                {
                    throw std::runtime_error("Function 'insertImut' expects exactly 3 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);
                const double *index = std::get_if<double>(&arguments[1]);

                if (!array || !*array || !index)
                {
                    throw std::runtime_error("Function 'insertImut' expects array, index and value arguments");
                }

                if (*index < 0 || *index != std::floor(*index))
                {
                    throw std::runtime_error("Index must be a non-negative integer");
                }

                if (*index > (*array)->elements.size())
                {
                    throw std::runtime_error("Index exceeds array length");
                }

                auto result = std::make_shared<ArrayValue>();
                result->elements = (*array)->elements;

                result->elements.insert(
                    result->elements.begin() + static_cast<std::size_t>(*index),
                    arguments[2]);

                return result;
            });

        functions.emplace(
            "insert",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 3)
                {
                    throw std::runtime_error("Function 'insert' expects exactly 3 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);
                const double *index = std::get_if<double>(&arguments[1]);

                if (!array || !*array || !index)
                {
                    throw std::runtime_error("Function 'insert' expects array, index and value arguments");
                }

                if (*index < 0 || *index != std::floor(*index))
                {
                    throw std::runtime_error("Index must be a non-negative integer");
                }

                if (*index > (*array)->elements.size())
                {
                    throw std::runtime_error("Index exceeds array length");
                }

                (*array)->elements.insert(
                    (*array)->elements.begin() + static_cast<std::size_t>(*index),
                    arguments[2]);

                //return "Por que tu tu tá tentando receber o valor de um 'insert'? O 'insert' não retorna nada mano";
            });

        functions.emplace(
            "slice",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 3)
                {
                    throw std::runtime_error("Function 'slice' expects exactly 3 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);
                const double *start = std::get_if<double>(&arguments[1]);
                const double *end = std::get_if<double>(&arguments[2]);

                if (!array || !*array || !start || !end)
                {
                    throw std::runtime_error("Function 'slice' expects array and two numeric arguments");
                }

                if (*start < 0 || *start != std::floor(*start) ||
                    *end < 0 || *end != std::floor(*end))
                {
                    throw std::runtime_error("Slice indices must be non-negative integers");
                }

                if (*start > (*array)->elements.size() ||
                    *end > (*array)->elements.size())
                {
                    throw std::runtime_error("Slice index exceeds array length");
                }

                if (*start > *end)
                {
                    throw std::runtime_error("Slice start cannot exceed end");
                }

                auto result = std::make_shared<ArrayValue>();

                result->elements.insert(
                    result->elements.end(),
                    (*array)->elements.begin() + static_cast<std::size_t>(*start),
                    (*array)->elements.begin() + static_cast<std::size_t>(*end));

                return result;
            });

        functions.emplace(
            "removeImut",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 2)
                {
                    throw std::runtime_error("Function 'removeImut' expects exactly 2 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);
                const double *index = std::get_if<double>(&arguments[1]);

                if (!array || !*array || !index)
                {
                    throw std::runtime_error("Function 'removeImut' expects array and numeric index arguments");
                }

                if (*index < 0 || *index != std::floor(*index))
                {
                    throw std::runtime_error("Index must be a non-negative integer");
                }

                if (*index >= (*array)->elements.size())
                {
                    throw std::runtime_error("Index exceeds array length");
                }

                auto result = std::make_shared<ArrayValue>();
                result->elements = (*array)->elements;

                result->elements.erase(
                    result->elements.begin() + static_cast<std::size_t>(*index));

                return result;
            });

        functions.emplace(
            "remove",
            [](const std::vector<RuntimeValue> &arguments) -> RuntimeValue
            {
                if (arguments.size() != 2)
                {
                    throw std::runtime_error("Function 'remove' expects exactly 2 arguments");
                }

                const auto *array = std::get_if<std::shared_ptr<ArrayValue>>(&arguments[0]);
                const double *index = std::get_if<double>(&arguments[1]);

                if (!array || !*array || !index)
                {
                    throw std::runtime_error("Function 'remove' expects array and numeric index arguments");
                }

                if (*index < 0 || *index != std::floor(*index))
                {
                    throw std::runtime_error("Index must be a non-negative integer");
                }

                if (*index >= (*array)->elements.size())
                {
                    throw std::runtime_error("Index exceeds array length");
                }

                (*array)->elements.erase(
                    (*array)->elements.begin() + static_cast<std::size_t>(*index));

                //return false;
            });

        interpreter.registerLibrary(
            "array",
            std::move(functions));
    }
}
