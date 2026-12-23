#ifndef OPENDOORS_FIELDS_HPP
#define OPENDOORS_FIELDS_HPP

#include <OpenDoor.h>
#include "detail/text.hpp"
#include <limits>
#include <type_traits>
#include <utility>

namespace opendoors {

enum class feature : unsigned short {
    info_file = DIS_INFOFILE, carrier_detection = DIS_CARRIERDETECT,
    timeout = DIS_TIMEOUT, local_override = DIS_LOCAL_OVERRIDE,
    baud_setting = DIS_BPS_SETTING, local_input = DIS_LOCAL_INPUT,
    sysop_keys = DIS_SYSOP_KEYS, dtr_disable = DIS_DTR_DISABLE, name_prompt = DIS_NAME_PROMPT,
    sighup = DIS_SIGHUP
};

struct disabled_features {
    unsigned short bits{};
    constexpr disabled_features() = default;
    constexpr explicit disabled_features(unsigned short value) : bits(value) {}
    constexpr disabled_features(feature f) : bits(static_cast<unsigned short>(f)) {}
    constexpr bool contains(feature f) const { return (bits & static_cast<unsigned short>(f)) != 0; }
};

constexpr disabled_features operator|(disabled_features set, feature value)
{
    set.bits |= static_cast<unsigned short>(value);
    return set;
}

enum class paging { disabled = PAGE_DISABLE, enabled = PAGE_ENABLE, hours = PAGE_USE_HOURS };
enum class event_state { deleted = ES_DELETED, enabled = ES_ENABLED, disabled = ES_DISABLED };
enum class flow_control { automatic = COM_DEFAULT_FLOW, rts_cts = COM_RTSCTS_FLOW, none = COM_NO_FLOW };
enum class communication {
    automatic, fossil = COM_FOSSIL, internal = COM_INTERNAL, windows = COM_WIN32,
    door32 = COM_DOOR32, socket = COM_SOCKET, stdio = COM_STDIO
};
enum class drop_format {
    dorinfo = DORINFO1, exitinfo = EXITINFO, ra1 = RA1EXITINFO, chain = CHAINTXT,
    sfdoors = SFDOORSDAT, callinfo = CALLINFO, gap = DOORSYS_GAP, doorway = DOORSYS_DRWY,
    quickbbs = QBBS275EXITINFO, custom = CUSTOM, wildcat = DOORSYS_WILDCAT,
    ra2 = RA2EXITINFO, tribbs = TRIBBSSYS, door32 = DOOR32SYS, bbsdev = BBSDEVDRP,
    doordrop = DOORDROPINI,
    none = NO_DOOR_FILE
};

} // namespace opendoors

namespace opendoors::detail {

enum class access { both, startup, live, read };

template<auto Member, access Access = access::both, bool Binary = false>
struct setting {
    static constexpr auto member = Member;
    static constexpr auto permissions = Access;
    static constexpr bool binary = Binary;
    using value_type = void;
};

template<auto Member, class Type, access Access = access::both>
struct typed_setting : setting<Member, Access> {
    using value_type = Type;
};

template<bool Binary, class T>
auto read_field(const T& value, encoding charset, encoding_errors policy)
{
    if constexpr (std::is_array_v<T>) {
        using item = std::remove_extent_t<T>;
        if constexpr (std::is_same_v<item, char> && !Binary) {
            return decode(field(value), charset, policy);
        } else {
            using result = decltype(read_field<Binary>(value[0], charset, policy));
            std::array<result, std::extent_v<T>> out{};
            for (std::size_t i = 0; i < out.size(); ++i)
                out[i] = read_field<Binary>(value[i], charset, policy);
            return out;
        }
    } else if constexpr (std::is_same_v<T, char*> || std::is_same_v<T, const char*>) {
        return decode(value ? value : "", charset, policy);
    } else {
        return value;
    }
}

inline std::string encoded_field(std::string_view value, encoding charset, encoding_errors policy)
{
    if (value.find('\0') != value.npos)
        throw error(errc::invalid_argument, "NUL in field");
    return charset == encoding::cp437 ? encode(value, policy) : decode(value, charset, policy);
}

// Prepare the entire replacement before changing any part of the record.
template<class T, bool Binary, class V>
auto prepare_field(const V& value, encoding charset, encoding_errors policy)
{
    if constexpr (std::is_array_v<T>) {
        using item = std::remove_extent_t<T>;
        constexpr auto count = std::extent_v<T>;
        if constexpr (std::is_same_v<item, char> && !Binary) {
            return fixed<count>(encoded_field(value, charset, policy), "field length");
        } else {
            using result = decltype(prepare_field<item, Binary>(value[0], charset, policy));
            std::array<result, count> out{};
            if (std::size(value) != count)
                throw error(errc::invalid_argument, "field array length");
            for (std::size_t i = 0; i < count; ++i)
                out[i] = prepare_field<item, Binary>(value[i], charset, policy);
            return out;
        }
    } else if constexpr (std::is_same_v<T, char*> || std::is_same_v<T, const char*>) {
        return encoded_field(value, charset, policy);
    } else if constexpr (std::is_integral_v<T>) {
        static_assert(std::is_integral_v<V>);
        if (std::cmp_less(+value, +std::numeric_limits<T>::lowest()) ||
            std::cmp_greater(+value, +std::numeric_limits<T>::max()))
            throw error(errc::invalid_argument, "field range");
        return static_cast<T>(value);
    } else {
        return T(value);
    }
}

template<class T, class V>
void assign_field(T& dest, const V& value)
{
    if constexpr (std::is_array_v<T>) {
        for (std::size_t i = 0; i < std::extent_v<T>; ++i)
            assign_field(dest[i], value[i]);
    } else {
        dest = value;
    }
}

// V6 borrows prompt pointers. Keep one stable backing object per field
// throughout the one-shot session, including returning shutdown.
template<class Tag, class V>
void store_field(tODControl& c, const V& value)
{
    auto& dest = c.*Tag::member;
    using item = std::remove_extent_t<std::remove_reference_t<decltype(dest)>>;
    if constexpr (std::is_same_v<item, char*> || std::is_same_v<item, const char*>) {
        static V storage;
        V replacement(value);
        storage.swap(replacement);
        if constexpr (std::is_same_v<V, std::string>)
            dest = storage.data();
        else
            for (std::size_t i = 0; i < storage.size(); ++i)
                dest[i] = storage[i].data();
    } else {
        assign_field(dest, value);
    }
}

} // namespace opendoors::detail

namespace opendoors::fields {
inline constexpr detail::setting<&tODControl::info_path, detail::access::startup> info_path{};

// Serial port settings.
inline constexpr detail::setting<&tODControl::baud, detail::access::startup> baud{};
inline constexpr detail::setting<&tODControl::od_connect_speed, detail::access::startup> connect_speed{};
inline constexpr detail::setting<&tODControl::od_com_address, detail::access::startup> com_address{};
inline constexpr detail::setting<&tODControl::od_com_irq, detail::access::startup> com_irq{};
inline constexpr detail::typed_setting<&tODControl::od_com_method, communication, detail::access::startup> com_method{};
inline constexpr detail::typed_setting<&tODControl::od_com_flow_control, flow_control, detail::access::startup> com_flow_control{};
inline constexpr detail::setting<&tODControl::od_com_rx_buf, detail::access::startup> com_rx_buf{};
inline constexpr detail::setting<&tODControl::od_com_tx_buf, detail::access::startup> com_tx_buf{};
inline constexpr detail::setting<&tODControl::od_com_fifo_trigger, detail::access::startup> com_fifo_trigger{};
inline constexpr detail::setting<&tODControl::od_com_no_fifo, detail::access::startup> com_no_fifo{};
inline constexpr detail::setting<&tODControl::od_no_fossil, detail::access::startup> no_fossil{};
inline constexpr detail::setting<&tODControl::od_use_socket, detail::access::startup> use_socket{};
inline constexpr detail::setting<&tODControl::port, detail::access::startup> port{};
inline constexpr detail::setting<&tODControl::od_open_handle, detail::access::startup> open_handle{};
inline constexpr detail::setting<&tODControl::od_cp437_to_utf8_out, detail::access::startup> cp437_to_utf8_out{};

// Caller and system information.
inline constexpr detail::setting<&tODControl::system_name> system_name{};
inline constexpr detail::setting<&tODControl::sysop_name> sysop_name{};
inline constexpr detail::setting<&tODControl::system_calls> system_calls{};
inline constexpr detail::setting<&tODControl::system_last_caller> system_last_caller{};
inline constexpr detail::setting<&tODControl::timelog_start_date> timelog_start_date{};
inline constexpr detail::setting<&tODControl::timelog_busyperhour> timelog_busyperhour{};
inline constexpr detail::setting<&tODControl::timelog_busyperday> timelog_busyperday{};
inline constexpr detail::setting<&tODControl::user_name> user_name{};
inline constexpr detail::setting<&tODControl::user_location> user_location{};
inline constexpr detail::setting<&tODControl::user_password> user_password{};
inline constexpr detail::setting<&tODControl::user_dataphone> user_dataphone{};
inline constexpr detail::setting<&tODControl::user_homephone> user_homephone{};
inline constexpr detail::setting<&tODControl::user_lasttime> user_lasttime{};
inline constexpr detail::setting<&tODControl::user_lastdate> user_lastdate{};
inline constexpr detail::setting<&tODControl::user_attribute> user_attribute{};
inline constexpr detail::setting<&tODControl::user_flags> user_flags{};
inline constexpr detail::setting<&tODControl::user_net_credit> user_net_credit{};
inline constexpr detail::setting<&tODControl::user_pending> user_pending{};
inline constexpr detail::setting<&tODControl::user_messages> user_messages{};
inline constexpr detail::setting<&tODControl::user_lastread> user_lastread{};
inline constexpr detail::setting<&tODControl::user_security> user_security{};
inline constexpr detail::setting<&tODControl::user_numcalls> user_numcalls{};
inline constexpr detail::setting<&tODControl::user_uploads> user_uploads{};
inline constexpr detail::setting<&tODControl::user_downloads> user_downloads{};
inline constexpr detail::setting<&tODControl::user_upk> user_upk{};
inline constexpr detail::setting<&tODControl::user_downk> user_downk{};
inline constexpr detail::setting<&tODControl::user_todayk> user_todayk{};
inline constexpr detail::setting<&tODControl::user_time_used> user_time_used{};
inline constexpr detail::setting<&tODControl::user_screen_length, detail::access::startup> user_screen_length{};
inline constexpr detail::setting<&tODControl::user_last_pwdchange> user_last_pwdchange{};
inline constexpr detail::setting<&tODControl::user_attrib2> user_attrib2{};
inline constexpr detail::setting<&tODControl::user_group> user_group{};
inline constexpr detail::typed_setting<&tODControl::event_status, event_state> event_status{};
inline constexpr detail::setting<&tODControl::event_starttime> event_starttime{};
inline constexpr detail::setting<&tODControl::event_errorlevel> event_errorlevel{};
inline constexpr detail::setting<&tODControl::event_days> event_days{};
inline constexpr detail::setting<&tODControl::event_force> event_force{};
inline constexpr detail::setting<&tODControl::event_last_run> event_last_run{};
inline constexpr detail::setting<&tODControl::user_netmailentered> user_netmailentered{};
inline constexpr detail::setting<&tODControl::user_echomailentered> user_echomailentered{};
inline constexpr detail::setting<&tODControl::user_logintime> user_logintime{};
inline constexpr detail::setting<&tODControl::user_logindate> user_logindate{};
inline constexpr detail::setting<&tODControl::user_timelimit, detail::access::startup> user_timelimit{};
inline constexpr detail::setting<&tODControl::user_loginsec> user_loginsec{};
inline constexpr detail::setting<&tODControl::user_account_credit> account_credit{};
inline constexpr detail::setting<&tODControl::user_num> user_num{};
inline constexpr detail::setting<&tODControl::user_readthru> user_readthru{};
inline constexpr detail::setting<&tODControl::user_numpages> user_numpages{};
inline constexpr detail::setting<&tODControl::user_downlimit> user_downlimit{};
inline constexpr detail::setting<&tODControl::user_timeofcreation> user_timeofcreation{};
inline constexpr detail::setting<&tODControl::user_logonpassword> user_logonpassword{};
inline constexpr detail::setting<&tODControl::user_wantchat> user_wantchat{};
inline constexpr detail::setting<&tODControl::user_ansi> user_ansi{};
inline constexpr detail::setting<&tODControl::user_deducted_time> user_deducted_time{};
inline constexpr detail::setting<&tODControl::user_menustack> user_menustack{};
inline constexpr detail::setting<&tODControl::user_menustackpointer> user_menustackpointer{};
inline constexpr detail::setting<&tODControl::user_handle> user_handle{};
inline constexpr detail::setting<&tODControl::user_comment> user_comment{};
inline constexpr detail::setting<&tODControl::user_firstcall> user_firstcall{};
inline constexpr detail::setting<&tODControl::user_combinedrecord> user_combinedrecord{};
inline constexpr detail::setting<&tODControl::user_birthday> user_birthday{};
inline constexpr detail::setting<&tODControl::user_subdate> user_subdate{};
inline constexpr detail::setting<&tODControl::user_screenwidth, detail::access::startup> user_screenwidth{};
inline constexpr detail::setting<&tODControl::user_language> user_language{};
inline constexpr detail::setting<&tODControl::user_date_format> user_date_format{};
inline constexpr detail::setting<&tODControl::user_forward_to> user_forward_to{};
inline constexpr detail::setting<&tODControl::user_error_free> user_error_free{};
inline constexpr detail::setting<&tODControl::sysop_next> sysop_next{};
inline constexpr detail::setting<&tODControl::user_emsi_session> user_emsi_session{};
inline constexpr detail::setting<&tODControl::user_emsi_crtdef> user_emsi_crtdef{};
inline constexpr detail::setting<&tODControl::user_emsi_protocols> user_emsi_protocols{};
inline constexpr detail::setting<&tODControl::user_emsi_capabilities> user_emsi_capabilities{};
inline constexpr detail::setting<&tODControl::user_emsi_requests> user_emsi_requests{};
inline constexpr detail::setting<&tODControl::user_emsi_software> user_emsi_software{};
inline constexpr detail::setting<&tODControl::user_hold_attr1> user_hold_attr1{};
inline constexpr detail::setting<&tODControl::user_hold_attr2> user_hold_attr2{};
inline constexpr detail::setting<&tODControl::user_hold_len> user_hold_len{};
inline constexpr detail::setting<&tODControl::user_reasonforchat> user_reasonforchat{};
inline constexpr detail::setting<&tODControl::user_callsign> user_callsign{};
inline constexpr detail::setting<&tODControl::user_msg_area> user_msg_area{};
inline constexpr detail::setting<&tODControl::user_file_area> user_file_area{};
inline constexpr detail::setting<&tODControl::user_protocol> user_protocol{};
inline constexpr detail::setting<&tODControl::user_file_group> user_file_group{};
inline constexpr detail::setting<&tODControl::user_last_birthday_check> user_last_birthday_check{};
inline constexpr detail::setting<&tODControl::user_sex> user_sex{};
inline constexpr detail::setting<&tODControl::user_xi_record> user_xi_record{};
inline constexpr detail::setting<&tODControl::user_msg_group> user_msg_group{};
inline constexpr detail::setting<&tODControl::user_avatar> user_avatar{};
inline constexpr detail::setting<&tODControl::user_org> user_org{};
inline constexpr detail::setting<&tODControl::user_address> user_address{};
inline constexpr detail::setting<&tODControl::user_pwd_crc> user_pwd_crc{};
inline constexpr detail::setting<&tODControl::user_logon_pwd_crc> user_logon_pwd_crc{};
inline constexpr detail::setting<&tODControl::user_last_cost_menu> user_last_cost_menu{};
inline constexpr detail::setting<&tODControl::user_menu_cost> user_menu_cost{};
inline constexpr detail::setting<&tODControl::user_rip> user_rip{};
inline constexpr detail::setting<&tODControl::user_rip_ver> user_rip_ver{};
inline constexpr detail::setting<&tODControl::user_attrib3> user_attrib3{};
inline constexpr detail::setting<&tODControl::user_expert> user_expert{};
inline constexpr detail::setting<&tODControl::system_last_handle> system_last_handle{};

// Door information file statistics.
inline constexpr detail::typed_setting<&tODControl::od_info_type, drop_format, detail::access::read> info_type{};
inline constexpr detail::setting<&tODControl::od_extended_info, detail::access::read> extended_info{};
inline constexpr detail::setting<&tODControl::od_node, detail::access::startup> node{};
inline constexpr detail::setting<&tODControl::od_ra_info, detail::access::read> ra_info{};

// Current program settings.
inline constexpr detail::setting<&tODControl::od_always_clear, detail::access::live> always_clear{};
inline constexpr detail::setting<&tODControl::od_force_local, detail::access::startup> force_local{};
inline constexpr detail::setting<&tODControl::od_chat_active, detail::access::read> chat_active{};
inline constexpr detail::setting<&tODControl::od_current_statusline, detail::access::read> current_statusline{};
inline constexpr detail::setting<&tODControl::od_error, detail::access::read> error{};
inline constexpr detail::setting<&tODControl::od_last_input, detail::access::read> last_input{};
inline constexpr detail::setting<&tODControl::od_logfile_disable> logfile_disable{};
inline constexpr detail::setting<&tODControl::od_logfile_name, detail::access::startup> logfile_name{};
inline constexpr detail::setting<&tODControl::od_maxtime, detail::access::startup> maxtime{};
inline constexpr detail::setting<&tODControl::od_maxtime_deduction, detail::access::read> maxtime_deduction{};
inline constexpr detail::typed_setting<&tODControl::od_okaytopage, paging, detail::access::live> okaytopage{};
inline constexpr detail::setting<&tODControl::od_pagestartmin, detail::access::live> pagestartmin{};
inline constexpr detail::setting<&tODControl::od_pageendmin, detail::access::live> pageendmin{};
inline constexpr detail::setting<&tODControl::od_page_pausing, detail::access::live> page_pausing{};
inline constexpr detail::setting<&tODControl::od_page_statusline> page_statusline{};
inline constexpr detail::setting<&tODControl::od_user_keyboard_on> user_keyboard_on{};
inline constexpr detail::setting<&tODControl::od_update_status_now> update_status_now{};
inline constexpr detail::setting<&tODControl::od_cur_attrib, detail::access::read> cur_attrib{};

// OpenDoors customization settings.
inline constexpr detail::setting<&tODControl::od_box_chars, detail::access::both, true> box_chars{};
inline constexpr detail::setting<&tODControl::od_cfg_text> cfg_text{};
inline constexpr detail::setting<&tODControl::od_cfg_lines> cfg_lines{};
inline constexpr detail::setting<&tODControl::od_config_filename, detail::access::startup> configuration_path{};
inline constexpr detail::setting<&tODControl::od_color_char, detail::access::live> color_char{};
inline constexpr detail::setting<&tODControl::od_color_delimiter, detail::access::live> color_delimiter{};
inline constexpr detail::setting<&tODControl::od_color_names> color_names{};
inline constexpr detail::setting<&tODControl::od_clear_on_exit, detail::access::live> clear_on_exit{};
inline constexpr detail::setting<&tODControl::od_default_rip_win> default_rip_win{};
inline constexpr detail::typed_setting<&tODControl::od_disable, disabled_features> disable{};
inline constexpr detail::setting<&tODControl::od_disable_dtr> disable_dtr{};
inline constexpr detail::setting<&tODControl::od_disable_inactivity> disable_inactivity{};
inline constexpr detail::setting<&tODControl::od_emu_simulate_modem> emu_simulate_modem{};
inline constexpr detail::setting<&tODControl::od_errorlevel, detail::access::startup> errorlevel{};
inline constexpr detail::setting<&tODControl::od_full_color> full_color{};
inline constexpr detail::setting<&tODControl::od_full_put> full_put{};
inline constexpr detail::setting<&tODControl::od_in_buf_size, detail::access::startup> in_buf_size{};
inline constexpr detail::setting<&tODControl::od_inactivity, detail::access::startup> inactivity{};
inline constexpr detail::setting<&tODControl::od_inactive_warning, detail::access::startup> inactive_warning{};
inline constexpr detail::setting<&tODControl::od_internal_debug> internal_debug{};
inline constexpr detail::setting<&tODControl::od_max_key_latency> max_key_latency{};
inline constexpr detail::setting<&tODControl::od_list_pause> list_pause{};
inline constexpr detail::setting<&tODControl::od_list_stop> list_stop{};
inline constexpr detail::setting<&tODControl::od_logfile_messages> logfile_messages{};
inline constexpr detail::setting<&tODControl::od_nocopyright> nocopyright{};
inline constexpr detail::setting<&tODControl::od_noexit, detail::access::read> noexit{};
inline constexpr detail::setting<&tODControl::od_no_ra_codes, detail::access::live> no_ra_codes{};
inline constexpr detail::setting<&tODControl::od_page_len, detail::access::live> page_len{};
inline constexpr detail::setting<&tODControl::od_prog_copyright> prog_copyright{};
inline constexpr detail::setting<&tODControl::od_prog_name> prog_name{};
inline constexpr detail::setting<&tODControl::od_prog_version> prog_version{};
inline constexpr detail::setting<&tODControl::od_reg_key> reg_key{};
inline constexpr detail::setting<&tODControl::od_reg_name> reg_name{};
inline constexpr detail::setting<&tODControl::od_silent_mode, detail::access::startup> silent_mode{};
inline constexpr detail::setting<&tODControl::od_status_on> status_on{};
inline constexpr detail::setting<&tODControl::od_spawn_freeze_time> spawn_freeze_time{};
inline constexpr detail::setting<&tODControl::od_swapping_disable> swapping_disable{};
inline constexpr detail::setting<&tODControl::od_swapping_noems> swapping_noems{};
inline constexpr detail::setting<&tODControl::od_swapping_path> swapping_path{};

// OpenDoors function key customizations.
inline constexpr detail::setting<&tODControl::key_chat> key_chat{};
inline constexpr detail::setting<&tODControl::key_dosshell> key_dosshell{};
inline constexpr detail::setting<&tODControl::key_drop2bbs> key_drop2bbs{};
inline constexpr detail::setting<&tODControl::key_hangup> key_hangup{};
inline constexpr detail::setting<&tODControl::key_keyboardoff> key_keyboardoff{};
inline constexpr detail::setting<&tODControl::key_lesstime> key_lesstime{};
inline constexpr detail::setting<&tODControl::key_lockout> key_lockout{};
inline constexpr detail::setting<&tODControl::key_moretime> key_moretime{};
inline constexpr detail::setting<&tODControl::key_status> key_status{};
inline constexpr detail::setting<&tODControl::key_sysopnext> key_sysopnext{};

// Additional function keys.
inline constexpr detail::setting<&tODControl::od_num_keys, detail::access::read> num_keys{};
inline constexpr detail::setting<&tODControl::od_hot_key, detail::access::read> hot_key{};
inline constexpr detail::setting<&tODControl::od_last_hot, detail::access::read> last_hot{};

// OpenDoors prompt customizations.
inline constexpr detail::setting<&tODControl::od_after_chat, detail::access::live> after_chat{};
inline constexpr detail::setting<&tODControl::od_after_shell, detail::access::live> after_shell{};
inline constexpr detail::setting<&tODControl::od_before_chat, detail::access::live> before_chat{};
inline constexpr detail::setting<&tODControl::od_before_shell, detail::access::live> before_shell{};
inline constexpr detail::setting<&tODControl::od_chat_reason, detail::access::live> chat_reason{};
inline constexpr detail::setting<&tODControl::od_continue, detail::access::live> continue_prompt{};
inline constexpr detail::setting<&tODControl::od_continue_yes, detail::access::live> continue_yes{};
inline constexpr detail::setting<&tODControl::od_continue_no, detail::access::live> continue_no{};
inline constexpr detail::setting<&tODControl::od_continue_nonstop, detail::access::live> continue_nonstop{};
inline constexpr detail::setting<&tODControl::od_day, detail::access::live> day{};
inline constexpr detail::setting<&tODControl::od_hanging_up, detail::access::live> hanging_up{};
inline constexpr detail::setting<&tODControl::od_exiting, detail::access::live> exiting{};
inline constexpr detail::setting<&tODControl::od_help_text, detail::access::live> help_text{};
inline constexpr detail::setting<&tODControl::od_help_text2, detail::access::live> help_text2{};
inline constexpr detail::setting<&tODControl::od_inactivity_timeout, detail::access::live> inactivity_timeout{};
inline constexpr detail::setting<&tODControl::od_inactivity_warning, detail::access::live> inactivity_warning{};
inline constexpr detail::setting<&tODControl::od_month, detail::access::live> month{};
inline constexpr detail::setting<&tODControl::od_no_keyboard, detail::access::live> no_keyboard{};
inline constexpr detail::setting<&tODControl::od_no_sysop, detail::access::live> no_sysop{};
inline constexpr detail::setting<&tODControl::od_no_response, detail::access::live> no_response{};
inline constexpr detail::setting<&tODControl::od_no_time, detail::access::live> no_time{};
inline constexpr detail::setting<&tODControl::od_offline, detail::access::live> offline{};
inline constexpr detail::setting<&tODControl::od_paging, detail::access::live> paging{};
inline constexpr detail::setting<&tODControl::od_press_key, detail::access::live> press_key{};
inline constexpr detail::setting<&tODControl::od_sending_rip, detail::access::live> sending_rip{};
inline constexpr detail::setting<&tODControl::od_status_line, detail::access::live> status_line{};
inline constexpr detail::setting<&tODControl::od_sysop_next, detail::access::live> sysop_next_prompt{};
inline constexpr detail::setting<&tODControl::od_time_left, detail::access::live> time_left{};
inline constexpr detail::setting<&tODControl::od_time_warning, detail::access::live> time_warning{};
inline constexpr detail::setting<&tODControl::od_want_chat, detail::access::live> want_chat{};
inline constexpr detail::setting<&tODControl::od_cmd_line_help> command_help{};

// OpenDoors color customizations.
inline constexpr detail::setting<&tODControl::od_chat_color1> chat_color1{};
inline constexpr detail::setting<&tODControl::od_chat_color2> chat_color2{};
inline constexpr detail::setting<&tODControl::od_list_comment_col> list_comment_col{};
inline constexpr detail::setting<&tODControl::od_list_name_col> list_name_col{};
inline constexpr detail::setting<&tODControl::od_list_offline_col> list_offline_col{};
inline constexpr detail::setting<&tODControl::od_list_size_col> list_size_col{};
inline constexpr detail::setting<&tODControl::od_list_title_col> list_title_col{};
inline constexpr detail::setting<&tODControl::od_local_win_col> local_win_col{};
inline constexpr detail::setting<&tODControl::od_continue_col> continue_col{};
inline constexpr detail::setting<&tODControl::od_menu_title_col> menu_title_col{};
inline constexpr detail::setting<&tODControl::od_menu_border_col> menu_border_col{};
inline constexpr detail::setting<&tODControl::od_menu_text_col> menu_text_col{};
inline constexpr detail::setting<&tODControl::od_menu_key_col> menu_key_col{};
inline constexpr detail::setting<&tODControl::od_menu_highlight_col> menu_highlight_col{};
inline constexpr detail::setting<&tODControl::od_menu_highkey_col> menu_highkey_col{};

// Platform-specific settings.
#ifdef ODPLAT_WIN32
inline constexpr detail::setting<&tODControl::od_app_icon, detail::access::startup> app_icon{};
inline constexpr detail::setting<&tODControl::od_cmd_show, detail::access::startup> cmd_show{};
#endif

} // namespace opendoors::fields

namespace opendoors::detail {

inline encoding field_encoding(const tODControl& c)
{
    return c.od_info_type == BBSDEVDRP || c.od_info_type == DOORDROPINI
        ? encoding::utf8 : encoding::cp437;
}

template<class Tag>
inline encoding setting_encoding(const tODControl& c)
{
    // Only identity fields from BBSDEV and DOORDROP contain UTF-8. Display prompts and
    // the other legacy record fields still belong to the CP437 interface.
    if constexpr (std::is_same_v<Tag, std::remove_const_t<decltype(fields::user_name)>> ||
                  std::is_same_v<Tag, std::remove_const_t<decltype(fields::user_handle)>> ||
                  std::is_same_v<Tag, std::remove_const_t<decltype(fields::user_location)>> ||
                  std::is_same_v<Tag, std::remove_const_t<decltype(fields::system_name)>> ||
                  std::is_same_v<Tag, std::remove_const_t<decltype(fields::sysop_name)>>)
        return field_encoding(c);
    return encoding::cp437;
}

template<class Tag>
auto read_setting(const tODControl& c, encoding_errors policy)
{
    using type = typename Tag::value_type;
    if constexpr (!std::is_void_v<type>)
        return static_cast<type>(c.*Tag::member);
    else
        return read_field<Tag::binary>(c.*Tag::member, setting_encoding<Tag>(c), policy);
}

// Only allow conversions matching the arguments supplied by V6.
inline void validate_template(std::string_view text, std::string_view types)
{
    for (;;) {
        auto pos = text.find('%');
        if (pos == text.npos) return;
        text.remove_prefix(pos + 1);
        if (text.starts_with('%')) {
            text.remove_prefix(1);
            continue;
        }
        if (text.starts_with('4')) text.remove_prefix(1);
        if (text.starts_with("lu")) text.remove_prefix(1);
        else if (text.starts_with('u')) throw error(errc::invalid_argument, "message conversion");
        if (text.empty() || types.empty() || types.front() != text.front())
            throw error(errc::invalid_argument, "message conversion");
        text.remove_prefix(1);
        types.remove_prefix(1);
    }
}

template<class Tag, class V>
auto replacement(Tag, const V& value, encoding charset, encoding_errors policy)
{
    using T = std::remove_reference_t<decltype(std::declval<tODControl&>().*Tag::member)>;
    using type = typename Tag::value_type;
    auto result = [&] {
        if constexpr (std::is_same_v<type, disabled_features>)
            return static_cast<T>(disabled_features(value).bits);
        else if constexpr (std::is_enum_v<type>) {
            static_assert(std::is_same_v<type, V>, "use the field's enum type");
            return prepare_field<T, false>(static_cast<int>(value), charset, policy);
        } else
            return prepare_field<T, Tag::binary>(value, charset, policy);
    }();
    if constexpr (std::is_same_v<Tag, std::remove_const_t<decltype(fields::time_warning)>>) {
        if (result.size() > 73)
            throw error(errc::invalid_argument, "time warning length");
        validate_template(result, "d");
    } else if constexpr (std::is_same_v<Tag, std::remove_const_t<decltype(fields::time_left)>>) {
        validate_template(result, "d");
    } else if constexpr (std::is_same_v<Tag, std::remove_const_t<decltype(fields::status_line)>>) {
        validate_template(result[1], "ssu");
    } else if constexpr (std::is_same_v<Tag, std::remove_const_t<decltype(fields::logfile_messages)>>) {
        validate_template(result[5], "d");
        validate_template(result[11], "s");
        validate_template(result[12], "s");
    }
    if constexpr (std::is_same_v<Tag, std::remove_const_t<decltype(fields::pagestartmin)>> ||
                  std::is_same_v<Tag, std::remove_const_t<decltype(fields::pageendmin)>>) {
        if (result < 0 || result >= 1440)
            throw error(errc::invalid_argument, "paging minute");
    } else if constexpr (std::is_same_v<Tag, std::remove_const_t<decltype(fields::user_menustackpointer)>>) {
        if (result >= 50) throw error(errc::invalid_argument, "menu stack index");
    }
    return result;
}

} // namespace opendoors::detail
#endif
