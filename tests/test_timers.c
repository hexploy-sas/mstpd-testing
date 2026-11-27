/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Received information ageing (802.1D-2004 17.21.23 updtRcvdInfoWhile, Port
 * Information state machine) and Transmit Hold Count (17.13.12, Port
 * Transmit state machine). One bridge; BPDUs injected on its root port.
 */

#include <stdio.h>
#include <linux/if_ether.h>
#include <linux/if_bridge.h>
#include <asm/byteorder.h>

#include "mstp.h"
#include "common.h"
#include "stp_params.h"

#define START_TICKS (MIGRATE_TIME + 1)
#define BURST 10
/* root path cost alternating with 0 to change the designated info */
#define ALT_COST 1000
/* a Transmit Hold Count below the default */
#define TX_HOLD_LOW 2

/* the root port receives the injected BPDUs, the designated port sends */
enum { P_ROOT, P_DESIG, NUM_PORTS };

static void setup(void **state, port_t *p[NUM_PORTS])
{
    bridge_t *br;

    assert_int_equal(alloc_bridge_ports(state, &br, "br0", TEST_MAC(1),
                                        (port_t *(*)[])p, NUM_PORTS), 0);
    MSTP_IN_set_bridge_enable(br, true);
    set_port_state(p[P_ROOT], true, SPEED_1000, DUPLEX_FULL);
    set_port_state(p[P_DESIG], true, SPEED_1000, DUPLEX_FULL);
    test_ticks(state, START_TICKS);
}

/* Received info kept for 3 x Hello Time, then aged out: the bridge
 * re-elects itself root */
static void info_aged_out(void **state)
{
    port_t *p[NUM_PORTS];
    CIST_PortStatus s;

    setup(state, p);
    port_rx_superior_bpdu(p[P_ROOT], 0, 0);
    assert_false(bridge_is_root(p[P_ROOT]->bridge));

    test_ticks(state, RCVD_INFO_TIME - 1);
    assert_false(bridge_is_root(p[P_ROOT]->bridge));
    MSTP_IN_get_cist_port_status(p[P_ROOT], &s);
    assert_int_equal(s.role, roleRoot);

    test_ticks(state, 1);
    assert_true(bridge_is_root(p[P_ROOT]->bridge));
    MSTP_IN_get_cist_port_status(p[P_ROOT], &s);
    assert_int_equal(s.role, roleDesignated);
}

/* Info with Message Age + 1 > Max Age is aged out at once */
static void info_message_age_limit(void **state)
{
    port_t *p[NUM_PORTS];

    setup(state, p);
    port_rx_superior_bpdu(p[P_ROOT], MAX_AGE_DEFAULT, 0);
    test_ticks(state, 1);
    assert_true(bridge_is_root(p[P_ROOT]->bridge));

    port_rx_superior_bpdu(p[P_ROOT], MAX_AGE_DEFAULT - 1, 0);
    test_ticks(state, 1);
    assert_false(bridge_is_root(p[P_ROOT]->bridge));
}

/* A burst of changes sends at most Transmit Hold Count BPDUs per port
 * before the next tick */
static void check_tx_hold(void **state, port_t *p[NUM_PORTS],
                          unsigned int hold)
{
    CIST_BridgeConfig cfg = {
        .tx_hold_count = hold,
        .set_tx_hold_count = true,
    };
    int before, i;

    /* setting the count resets txCount and sends pending info at once */
    before = port_num_tx_bpdu(p[P_DESIG]);
    assert_int_equal(MSTP_IN_set_cist_bridge_config(p[P_ROOT]->bridge,
                                                    &cfg), 0);
    /* each root path cost change gives new designated info */
    for (i = 0; i < BURST; ++i)
        port_rx_superior_bpdu(p[P_ROOT], 0, (i % 2) ? 0 : ALT_COST);
    assert_int_equal(port_num_tx_bpdu(p[P_DESIG]) - before, hold);
}

static void tx_hold_count(void **state)
{
    port_t *p[NUM_PORTS];

    setup(state, p);
    port_rx_superior_bpdu(p[P_ROOT], 0, 0);
    test_ticks(state, 1);

    check_tx_hold(state, p, TX_HOLD_LOW);
    check_tx_hold(state, p, TX_HOLD_DEFAULT);
}

int main(int argc, char *argv[])
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(info_aged_out, prepare_test, teardown_test),
        cmocka_unit_test_setup_teardown(info_message_age_limit, prepare_test, teardown_test),
        cmocka_unit_test_setup_teardown(tx_hold_count, prepare_test, teardown_test),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
