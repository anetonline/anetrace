#include "check.hpp"

void check_reopen()
{
    expect(opendoors::errc::already_initialized, [] {
        auto session = opendoors::door::builder().local().silent().open();
    });
}
