/* SPDX-License-Identifier: GPL-2.0-or-later */
/*
 * Topology Change state machine (802.1D-2004 17.31): a TC received on a
 * port flushes the other non-edge ports only; restrictedTcn (802.1Q-2005
 * 13.25.15) stops the propagation.
 *   br0 P_ROOT: root port, superior BPDUs injected
 *   br0 P_TO_BR2 <-> br2, br0 P_TO_BR3 <-> br3: designated, non-edge
 *   br0 P_EDGE: admin edge, no peer
 */

#include <stdio.h>
#include <linux/if_ether.h>
#include <linux/if_bridge.h>
#include <asm/byteorder.h>

#include "mstp.h"
#include "common.h"
#include "stp_params.h"

#define SETTLE_TICKS 20
#define ROOT_PORT_FLAGS (BPDU_FLAGS_ROLE_SET(encodedRoleDesignated) \
                         | (1 << offsetLearnig) | (1 << offsetForwarding))
#define TC_FLAG (1 << offsetTc)

/* ports of br0 */
enum { P_ROOT, P_TO_BR2, P_TO_BR3, P_EDGE, NUM_BR0_PORTS };

struct topo {
    bridge_t *br0, *br2, *br3;
    port_t *p0[NUM_BR0_PORTS], *p2[1], *p3[1];
};

static void rx_root_bpdu(port_t *p, bool tc)
{
    bpdu_t b;

    make_bpdu(&b, protoRSTP, bpduTypeRST, SUPERIOR_PRIO, NEIGHBOUR_MAC,
              ROOT_PORT_FLAGS | (tc ? TC_FLAG : 0));
    port_rx_bpdu(p, &b, RST_BPDU_SIZE);
}

/* the injected root sends a BPDU every tick */
static void ticks_with_root(void **state, struct topo *t, int n)
{
    while (n--) {
        rx_root_bpdu(t->p0[P_ROOT], false);
        test_one_second(state);
    }
}

static void build(void **state, struct topo *t, bool restricted_tcn)
{
    CIST_PortConfig edge = {
        .admin_edge_port = true,
        .set_admin_edge_port = true,
    };
    CIST_PortConfig rtcn = {
        .restricted_tcn = restricted_tcn,
        .set_restricted_tcn = true,
    };
    CIST_PortStatus s;
    int i;

    assert_int_equal(alloc_bridge_ports(state, &t->br0, "br0", TEST_MAC(1),
                                        &t->p0, NUM_BR0_PORTS), 0);
    assert_int_equal(alloc_bridge_ports(state, &t->br2, "br2", TEST_MAC(2),
                                        &t->p2, 1), 0);
    assert_int_equal(alloc_bridge_ports(state, &t->br3, "br3", TEST_MAC(3),
                                        &t->p3, 1), 0);
    assert_int_equal(MSTP_IN_set_cist_port_config(t->p0[P_ROOT], &rtcn), 0);
    assert_int_equal(MSTP_IN_set_cist_port_config(t->p0[P_EDGE], &edge), 0);
    link_ports(t->p0[P_TO_BR2], t->p2[0]);
    link_ports(t->p0[P_TO_BR3], t->p3[0]);
    MSTP_IN_set_bridge_enable(t->br0, true);
    MSTP_IN_set_bridge_enable(t->br2, true);
    MSTP_IN_set_bridge_enable(t->br3, true);
    for (i = 0; i < NUM_BR0_PORTS; ++i)
        set_port_state(t->p0[i], true, SPEED_1000, DUPLEX_FULL);
    ticks_with_root(state, t, SETTLE_TICKS);

    MSTP_IN_get_cist_port_status(t->p0[P_ROOT], &s);
    assert_int_equal(s.role, roleRoot);
    assert_int_equal(s.state, BR_STATE_FORWARDING);
    for (i = P_TO_BR2; i <= P_TO_BR3; ++i) {
        MSTP_IN_get_cist_port_status(t->p0[i], &s);
        assert_int_equal(s.role, roleDesignated);
        assert_int_equal(s.state, BR_STATE_FORWARDING);
        assert_false(s.oper_edge_port);
    }
    MSTP_IN_get_cist_port_status(t->p0[P_EDGE], &s);
    assert_true(s.oper_edge_port);
    assert_int_equal(s.state, BR_STATE_FORWARDING);
}

static void flush_counts(struct topo *t, int n[NUM_BR0_PORTS])
{
    int i;

    for (i = 0; i < NUM_BR0_PORTS; ++i)
        n[i] = port_num_flush(t->p0[i]);
}

/* TC received on the root port: the other non-edge ports are flushed; the
 * receiving port and the edge port are not */
static void tc_flushes_other_non_edge_ports(void **state)
{
    struct topo t;
    int before[NUM_BR0_PORTS], after[NUM_BR0_PORTS];

    build(state, &t, false);
    flush_counts(&t, before);

    rx_root_bpdu(t.p0[P_ROOT], true);
    flush_counts(&t, after);

    assert_int_equal(after[P_ROOT], before[P_ROOT]);
    assert_true(after[P_TO_BR2] > before[P_TO_BR2]);
    assert_true(after[P_TO_BR3] > before[P_TO_BR3]);
    assert_int_equal(after[P_EDGE], before[P_EDGE]);
}

/* restrictedTcn on the root port: a received TC is not propagated */
static void tcn_guard_stops_propagation(void **state)
{
    struct topo t;
    int before[NUM_BR0_PORTS], after[NUM_BR0_PORTS], i;

    build(state, &t, true);
    flush_counts(&t, before);

    rx_root_bpdu(t.p0[P_ROOT], true);
    ticks_with_root(state, &t, 2);
    flush_counts(&t, after);

    for (i = 0; i < NUM_BR0_PORTS; ++i)
        assert_int_equal(after[i], before[i]);
}

int main(int argc, char *argv[])
{
    const struct CMUnitTest tests[] = {
        cmocka_unit_test_setup_teardown(tc_flushes_other_non_edge_ports, prepare_test, teardown_test),
        cmocka_unit_test_setup_teardown(tcn_guard_stops_propagation, prepare_test, teardown_test),
    };

    return cmocka_run_group_tests(tests, NULL, NULL);
}
