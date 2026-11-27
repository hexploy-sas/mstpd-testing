/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Port protection features: BPDU guard, root guard (restrictedRole,
 * 802.1Q-2005 13.25.14) and BPDU filter. One bridge, two ports without peer;
 * the test port has the feature, the reference port has not; BPDUs injected.
 */

#include <stdio.h>
#include <linux/if_ether.h>
#include <linux/if_bridge.h>
#include <asm/byteorder.h>

#include "mstp.h"
#include "common.h"
#include "stp_params.h"

#define START_TICKS (MIGRATE_TIME + 1)
#define OBSERVE_TICKS 10

enum { P_TEST, P_REF, NUM_PORTS };

static void setup(void **state, port_t *p[NUM_PORTS], CIST_PortConfig *cfg)
{
    bridge_t *br;

    assert_int_equal(alloc_bridge_ports(state, &br, "br0", TEST_MAC(1),
                                        (port_t *(*)[])p, NUM_PORTS), 0);
    assert_int_equal(MSTP_IN_set_cist_port_config(p[P_TEST], cfg), 0);
    MSTP_IN_set_bridge_enable(br, true);
    set_port_state(p[P_TEST], true, SPEED_1000, DUPLEX_FULL);
    set_port_state(p[P_REF], true, SPEED_1000, DUPLEX_FULL);
    test_ticks(state, START_TICKS);
}

/* BPDU guard: BPDU received -> error flag, port shut down once, BPDU not
 * processed; the flag clears at the next link up */
static void bpdu_guard(void **state)
{
    CIST_PortConfig cfg = {
        .bpdu_guard_port = true,
        .set_bpdu_guard_port = true,
        .admin_edge_port = true,
        .set_admin_edge_port = true,
    };
    port_t *p[NUM_PORTS];
    CIST_PortStatus s;

    setup(state, p, &cfg);
    MSTP_IN_get_cist_port_status(p[P_TEST], &s);
    assert_false(s.bpdu_guard_error);

    port_rx_superior_bpdu(p[P_TEST], 0, 0);
    MSTP_IN_get_cist_port_status(p[P_TEST], &s);
    assert_true(s.bpdu_guard_error);
    assert_int_equal(port_num_shutdown(p[P_TEST]), 1);
    assert_true(bridge_is_root(p[P_TEST]->bridge));

    set_port_state(p[P_TEST], false, SPEED_1000, DUPLEX_FULL);
    set_port_state(p[P_TEST], true, SPEED_1000, DUPLEX_FULL);
    MSTP_IN_get_cist_port_status(p[P_TEST], &s);
    assert_false(s.bpdu_guard_error);

    /* reference port: BPDU processed, no shutdown */
    port_rx_superior_bpdu(p[P_REF], 0, 0);
    assert_int_equal(port_num_shutdown(p[P_REF]), 0);
    assert_false(bridge_is_root(p[P_REF]->bridge));
}

/* Root guard: superior BPDU on a restricted port -> not root port, bridge
 * stays root; the same BPDU on the reference port makes it root port */
static void root_guard(void **state)
{
    CIST_PortConfig cfg = {
        .restricted_role = true,
        .set_restricted_role = true,
    };
    port_t *p[NUM_PORTS];
    CIST_PortStatus s;

    setup(state, p, &cfg);

    port_rx_superior_bpdu(p[P_TEST], 0, 0);
    test_ticks(state, 1);
    MSTP_IN_get_cist_port_status(p[P_TEST], &s);
    assert_int_equal(s.role, roleAlternate);
    assert_int_not_equal(s.state, BR_STATE_FORWARDING);
    assert_true(bridge_is_root(p[P_TEST]->bridge));
    MSTP_IN_get_cist_port_status(p[P_REF], &s);
    assert_int_equal(s.role, roleDesignated);

    port_rx_superior_bpdu(p[P_REF], 0, 0);
    test_ticks(state, 1);
    MSTP_IN_get_cist_port_status(p[P_REF], &s);
    assert_int_equal(s.role, roleRoot);
    assert_false(bridge_is_root(p[P_REF]->bridge));
}

/* BPDU filter: no BPDU sent; received BPDUs dropped and counted */
static void bpdu_filter(void **state)
{
    CIST_PortConfig cfg = {
        .bpdu_filter_port = true,
        .set_bpdu_filter_port = true,
    };
    port_t *p[NUM_PORTS];
    CIST_PortStatus s;

    setup(state, p, &cfg);
    test_ticks(state, OBSERVE_TICKS);
    assert_int_equal(port_num_tx_bpdu(p[P_TEST]), 0);
    assert_true(port_num_tx_bpdu(p[P_REF]) > 0);

    port_rx_superior_bpdu(p[P_TEST], 0, 0);
    port_rx_superior_bpdu(p[P_TEST], 0, 0);
    MSTP_IN_get_cist_port_status(p[P_TEST], &s);
    assert_int_equal(s.num_rx_bpdu_filtered, 2);
    assert_true(bridge_is_root(p[P_TEST]->bridge));
}

int main(int argc, char *argv[])
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(bpdu_guard, prepare_test, teardown_test),
        cmocka_unit_test_setup_teardown(root_guard, prepare_test, teardown_test),
        cmocka_unit_test_setup_teardown(bpdu_filter, prepare_test, teardown_test),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
