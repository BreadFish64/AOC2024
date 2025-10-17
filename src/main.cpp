#include <algorithm>
#include <concepts>
#include <meta>
#include <ranges>
#include <string>
#include <string_view>
#include <vector>

#include <rapidjson/document.h>
#include <rapidjson/stringbuffer.h>
#include <rapidjson/writer.h>

template <class T>
concept RapidJSONWriter = std::meta::template_of(^^T) == ^^rapidjson::Writer;

using Writer = rapidjson::Writer<rapidjson::StringBuffer>;

template <class T>
concept CharType = std::same_as<T, char>;

template <class T>
concept StringMap = requires(const T& obj) {
    { obj.begin()->first } -> std::convertible_to<std::string_view>;
};

struct DefaultSerializer {
    static void operator()(Writer& writer, std::floating_point auto obj) { writer.Double(double{obj}); }

    template <std::signed_integral I>
        requires(!CharType<I>)
    static void operator()(Writer& writer, I obj) {
        writer.Int64(int64_t{obj});
    }

    template <std::unsigned_integral U>
        requires(!CharType<U>)
    static void operator()(Writer& writer, U obj) {
        writer.Uint64(uint64_t{obj});
    }

    static void operator()(Writer& writer, std::convertible_to<std::string_view> auto const& str) {
        auto view = static_cast<std::string_view>(str);
        writer.String(view.data(), view.size());
    }

    static void operator()(Writer& writer, CharType auto str) { writer.String(&str, 1); }

    template <std::ranges::forward_range Range>
        requires(!std::convertible_to<Range, std::string_view> && !StringMap<Range>)
    static void operator()(Writer& writer, const Range& range) {
        writer.StartArray();
        std::ranges::for_each(
            range, [&writer]<class Element>(const Element& element) { DefaultSerializer{}(writer, element); });
        writer.EndArray();
    }

    template <StringMap Map>
    static void operator()(Writer& writer, const Map& range) {
        writer.StartObject();
        std::ranges::for_each(range, [&writer]<class Element>(const Element& element) {
            auto [key, value] = element;
            std::string_view keyView{key};
            writer.Key(keyView.data(), keyView.size());
            DefaultSerializer{}(writer, value);
        });
        writer.EndArray();
    }

    template <class T>
        requires(std::meta::is_aggregate_type(^^T))
    static void operator()(Writer& writer, const T& object) {
        static constexpr std::span<const std::meta::info> members =
            std::define_static_array(std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::unchecked()));
        writer.StartObject();
        template for (constexpr std::meta::info member : members) {
            static constexpr std::string_view memberName = std::meta::identifier_of(member);
            writer.Key(memberName.data(), memberName.size());
            DefaultSerializer{}(writer, object.[:member:]);
        }
        writer.EndObject();
    }
};

#include <map>
#include <print>

struct Example {
    int x;
    float y;
    std::vector<std::string> v;
    char c;
    std::map<std::string, float> m;
};

int main() {
    rapidjson::StringBuffer string;
    rapidjson::Writer writer{string};
    DefaultSerializer{}(writer, Example{
                                    .x = 1,
                                    .y = 2,
                                    .v = {"Hello", "World"},
                                    .c = '!',
                                    .m = {{"a", 1}, {"b", 2}},
                                });

    std::string_view str{string.GetString(), string.GetLength()};

    std::println("{}\n", str);
}