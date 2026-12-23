#ifndef OPENDOORS_DETAIL_EDIT_HPP
#define OPENDOORS_DETAIL_EDIT_HPP

namespace opendoors::detail {

// The editor passes no user data. Keep storage owned by the calling stack
// even if a resize moves it or the session ends before the editor returns.
struct editor {
    std::vector<char> bytes;
    const std::function<bool()>& menu;
    std::exception_ptr failure;
    bool utf8{};
    static inline thread_local editor* current{};
    editor* previous;

    editor(std::size_t capacity, const std::function<bool()>& fn)
        : bytes(capacity), menu(fn), previous(std::exchange(current, this)) {}
    ~editor() { current = previous; }

    static void* grow(void*, UINT size) noexcept
    {
        try {
            current->bytes.resize(size);
            return current->bytes.data();
        } catch (...) {
            current->failure = std::current_exception();
            return nullptr;
        }
    }

    static tODEditMenuResult choose(void*) noexcept
    {
        if (current->utf8) od_set_input_utf8(false);
        try {
            bool done = current->menu();
            if (current->utf8) od_set_input_utf8(true);
            return done ? EDIT_MENU_EXIT_EDITOR : EDIT_MENU_DO_NOTHING;
        }
        catch (...) {
            current->failure = std::current_exception();
            return EDIT_MENU_EXIT_EDITOR;
        }
    }
};

} // namespace opendoors::detail

namespace opendoors {

inline void door::require_idle()
{
    native_.check_active();
    if (!input_.idle())
        throw error(errc::unsupported, "pending decoded input");
}

inline std::chrono::milliseconds door::elapsed() const
{
    DWORD seconds{};
    WORD fraction{};
    native_.checked("session time", [&] { od_get_time(&seconds, &fraction); });
    return std::chrono::seconds(seconds) + std::chrono::milliseconds(fraction);
}

inline std::optional<byte_event> door::byte_input(detail::wait limit, input_mode mode)
{
    native_.check_active();
    bool mapped = mode == input_mode::cp437 || mode == input_mode::cp437_raw_controls;
    if (!mapped && input_.replay)
        throw error(errc::unsupported, "pending decoded event");
    if (input_.expired(native_, limit))
        return {};
    auto flags = mode == input_mode::raw ? GETIN_RAW :
        (mode == input_mode::raw_controls || mode == input_mode::cp437_raw_controls)
            ? GETIN_RAWCTRL : GETIN_NORMAL;
    bool utf8 = mapped && detail::terminal(native_).charset == encoding::utf8;
    bool local = detail::local(native_);
    for (unsigned polls = 0; ; ++polls) {
        if (!limit.absolute && !limit.relative && polls == 64)
            return {};
        if (mapped && input_.orphaned()) {
            input_.take_byte();
            continue;
        }
        auto s = mapped ? std::exchange(input_.replay, {}) : input_.take_byte();
        if (!s)
            s = detail::read_sample(native_, limit, flags);
        if (!s)
            return {};
        auto source = s->remote && !local ? origin::remote : origin::local;
        input_.after_cr[static_cast<unsigned>(source)] = 0;
        if (!utf8 || !s->remote)
            return byte_event{s->byte, s->extended, source};
        auto decoded = input_.accept(*s, true, local, encoding_errors::replace);
        if (!decoded)
            continue;
        if (auto scalar = std::get_if<char32_t>(&decoded->value)) {
            if (auto byte = detail::cp437_byte(*scalar))
                return byte_event{*byte, false, source};
        } else {
            return byte_event{s->byte, true, source};
        }
    }
}

inline std::optional<byte_event> door::read_byte_event(std::optional<duration> timeout, input_mode mode)
{
    return byte_input(detail::deadline(native_, timeout), mode);
}

inline std::optional<byte_event> door::read_byte_event_until(std::chrono::milliseconds deadline,
                                                             input_mode mode)
{
    return byte_input(detail::absolute_wait(deadline), mode);
}

inline char door::key_byte(bool wait)
{
    require_idle();
    return native_.call([&](auto&) { return od_get_key(wait); });
}

inline char door::answer_byte(std::string_view choices)
{
    require_idle();
    auto keys = detail::c_string(choices);
    if (keys.find_first_not_of('\n') == std::string::npos)
        throw error(errc::invalid_argument, "answer choices");
    return native_.call([&](auto&) { return od_get_answer(keys.c_str()); });
}

inline std::string door::input_bytes(std::size_t capacity, unsigned char low, unsigned char high)
{
    require_idle();
    auto size = detail::byte_count(capacity);
    if (!size || low > high) throw error(errc::invalid_argument, "input range");
    std::vector<char> buffer(capacity + 1);
    native_.checked("input bytes", [&] { od_input_str(buffer.data(), size, low, high); });
    return buffer.data();
}

inline edit_result door::edit_field(position at, std::string_view format,
                                    std::string_view initial, field_options o)
{
    require_idle();
    auto mask = detail::encoded_field(format, encoding::cp437, native_.policy);
    auto text = detail::encoded_field(initial, encoding::cp437, native_.policy);
    text.resize(std::max<std::size_t>(text.size(), 81));
    WORD flags = (initial.empty() ? 0 : EDIT_FLAG_EDIT_STRING)
        | (o.no_redraw ? EDIT_FLAG_NO_REDRAW : 0) | (o.field_mode ? EDIT_FLAG_FIELD_MODE : 0)
        | (o.strict ? EDIT_FLAG_STRICT_INPUT : 0) | (o.password ? EDIT_FLAG_PASSWORD_MODE : 0)
        | (o.cancel ? EDIT_FLAG_ALLOW_CANCEL : 0) | (o.fill ? EDIT_FLAG_FILL_STRING : 0)
        | (o.auto_enter ? EDIT_FLAG_AUTO_ENTER : 0) | (o.auto_delete ? EDIT_FLAG_AUTO_DELETE : 0)
        | (o.keep_blank ? EDIT_FLAG_KEEP_BLANK : 0) | (o.permanent_literals ? EDIT_FLAG_PERMALITERAL : 0)
        | (o.leave_blank ? EDIT_FLAG_LEAVE_BLANK : 0) | (o.show_size ? EDIT_FLAG_SHOW_SIZE : 0)
        | (o.cp437 ? EDIT_FLAG_CP437 : 0) | (o.unrestricted ? EDIT_FLAG_UNRESTRICTED : 0);
    const auto row = detail::coordinate(at.row);
    const auto column = detail::coordinate(at.column);
    WORD result{};
    bool utf8 = (o.cp437 || o.unrestricted) && detail::terminal(native_).charset == encoding::utf8;
    native_.checked("edit field", [&] {
        if (utf8) od_set_input_utf8(true);
        result = od_edit_str(text.data(), mask.data(), row, column,
            o.normal, o.highlight, o.blank, flags);
        if (utf8) od_set_input_utf8(false);
        return result != EDIT_RETURN_ERROR;
    });
    edit_action action;
    switch (result) {
    case EDIT_RETURN_ACCEPT: action = edit_action::accepted; break;
    case EDIT_RETURN_CANCEL: action = edit_action::cancelled; break;
    case EDIT_RETURN_PREVIOUS: action = edit_action::previous; break;
    case EDIT_RETURN_NEXT: action = edit_action::next; break;
    default: throw error(errc::native, "field result");
    }
    return {action, detail::decode(text.c_str(), encoding::cp437, native_.policy)};
}

inline std::string door::edit_multiline(std::string_view initial, multiline_options o)
{
    require_idle();
    auto text = detail::encoded_field(initial, encoding::cp437, native_.policy);
    if (text.size() >= o.capacity || o.capacity > std::numeric_limits<UINT>::max())
        throw error(errc::invalid_argument, "editor capacity");
    tODEditOptions options{};
    if (o.area) {
        options.nAreaLeft = detail::coordinate(o.area->left);
        options.nAreaRight = detail::coordinate(o.area->right);
        options.nAreaTop = detail::coordinate(o.area->top);
        options.nAreaBottom = detail::coordinate(o.area->bottom);
    }
    switch (o.format) {
    case text_format::paragraphs: options.TextFormat = FORMAT_PARAGRAPH_BREAKS; break;
    case text_format::lines: options.TextFormat = FORMAT_LINE_BREAKS; break;
    case text_format::ftsc: options.TextFormat = FORMAT_FTSC_MESSAGE; break;
    case text_format::no_wrap: options.TextFormat = FORMAT_NO_WORDWRAP; break;
    }
    if (o.cp437) options.dwEditFlags = EFLAG_CP437;
    if (o.on_menu) options.pfMenuCallback = detail::editor::choose;
    if (o.grow) options.pfBufferRealloc = detail::editor::grow;
    detail::editor edit(o.capacity, o.on_menu);
    edit.utf8 = o.cp437 && detail::terminal(native_).charset == encoding::utf8;
    std::copy(text.begin(), text.end(), edit.bytes.begin());
    native_.checked("multiline editor", [&] {
        if (edit.utf8) od_set_input_utf8(true);
        auto status = od_multiline_edit(edit.bytes.data(), static_cast<UINT>(o.capacity), &options);
        if (edit.utf8) od_set_input_utf8(false);
        if (edit.failure) std::rethrow_exception(edit.failure);
        return status == OD_MULTIEDIT_SUCCESS;
    });
    return detail::decode(edit.bytes.data(), encoding::cp437, native_.policy);
}

inline popup_result door::popup_menu(position at, std::string_view title, std::string_view items,
                                     popup_options o)
{
    require_idle();
    if (at.column < 0 || at.column >= 80 || at.row < 0 || at.row >= 25)
        throw error(errc::invalid_argument, "popup position");
    auto label = detail::encoded_field(title, encoding::cp437, native_.policy);
    auto list = detail::encoded_field(items, encoding::cp437, native_.policy);
    WORD flags = (o.cancel ? MENU_ALLOW_CANCEL : 0) | (o.pulldown ? MENU_PULLDOWN : 0)
        | (o.keep ? MENU_KEEP : 0);
    INT result{};
    native_.checked("popup menu", [&] {
        result = od_popup_menu(label.data(), list.data(), at.column + 1, at.row + 1, o.level, flags);
        return result != POPUP_ERROR;
    });
    switch (result) {
    case POPUP_ESCAPE: return popup_navigation::cancel;
    case POPUP_LEFT: return popup_navigation::left;
    case POPUP_RIGHT: return popup_navigation::right;
    default: return static_cast<std::size_t>(result - 1);
    }
}

inline void door::dismiss_popup(int level)
{
    native_.checked("dismiss popup", [&] {
        return od_popup_menu(nullptr, nullptr, 1, 1, level, MENU_DESTROY) != POPUP_ERROR;
    });
}

} // namespace opendoors
#endif
