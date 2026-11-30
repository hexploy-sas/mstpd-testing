ACLOCAL_AMFLAGS = -I m4

sbin_PROGRAMS = mstpd mstpctl

mstpd_SOURCES = \
	main.c epoll_loop.c epoll_loop.h clock_gettime.h brmon.c \
	bridge_track.c bridge_track.h driver.h bridge_ctl.h libnetlink.c \
	libnetlink.h mstp.c mstp.h packet.c packet.h netif_utils.c \
	netif_utils.h ctl_socket_server.c ctl_socket_server.h hmac_md5.c \
	list.h log.h driver_deps.c

mstpctl_SOURCES = \
	ctl_main.c ctl_socket_client.c ctl_socket_client.h ctl_functions.h

mstpd_CFLAGS = \
	-Os -Wall -D_REENTRANT -D__LINUX__ -I. \
	-D_GNU_SOURCE
if ENABLE_DEVEL
  mstpd_CFLAGS += -g3 -O0 -Werror
endif
mstpctl_CFLAGS = $(mstpd_CFLAGS)

# unit testing
LOG_DRIVER = env AM_TAP_AWK='$(AWK)' $(SHELL) $(top_srcdir)/tap-driver.sh
AM_TESTS_ENVIRONMENT = CMOCKA_MESSAGE_OUTPUT=TAP

check_PROGRAMS = \
	tests/test_digest \
	tests/test_portcost \
	tests/test_mst_tcn_discarding \
	tests/test_migration \
	tests/test_bridge_config \
	tests/test_priority_vector \
	tests/test_bpdu_rx \
	tests/test_bpdu_tx \
	tests/test_edge \
	tests/test_guards \
	tests/test_topology_change \
	tests/test_timers \
	tests/test_p2p \
	tests/test_bridge_track \
	tests/test_brmon \
	tests/test_mstpctl \
	tests/test_sim_rstp_ring \
	tests/test_sim_dual_homed \
	tests/test_sim_line \
	tests/test_sim_stp_interop \
	$(NULL)
TESTS = $(check_PROGRAMS)

TEST_COMMON = tests/common.c tests/common.h tests/stp_params.h hmac_md5.c \
	mstp.c mstp.h

tests_test_digest_SOURCES = $(TEST_COMMON) tests/test_digest.c
tests_test_digest_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_digest_LDADD = $(CMOCKA_LIBS)

tests_test_portcost_SOURCES = $(TEST_COMMON) tests/test_portcost.c
tests_test_portcost_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_portcost_LDADD = $(CMOCKA_LIBS)

tests_test_mst_tcn_discarding_SOURCES = $(TEST_COMMON) tests/test_mst_tcn_discarding.c
tests_test_mst_tcn_discarding_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_mst_tcn_discarding_LDADD = $(CMOCKA_LIBS)

tests_test_migration_SOURCES = $(TEST_COMMON) tests/test_migration.c
tests_test_migration_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_migration_LDADD = $(CMOCKA_LIBS)

tests_test_bridge_config_SOURCES = $(TEST_COMMON) tests/test_bridge_config.c
tests_test_bridge_config_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_bridge_config_LDADD = $(CMOCKA_LIBS)

tests_test_priority_vector_SOURCES = $(TEST_COMMON) tests/test_priority_vector.c
tests_test_priority_vector_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_priority_vector_LDADD = $(CMOCKA_LIBS)

tests_test_bpdu_rx_SOURCES = $(TEST_COMMON) tests/test_bpdu_rx.c
tests_test_bpdu_rx_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_bpdu_rx_LDADD = $(CMOCKA_LIBS)

tests_test_bpdu_tx_SOURCES = $(TEST_COMMON) tests/test_bpdu_tx.c
tests_test_bpdu_tx_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_bpdu_tx_LDADD = $(CMOCKA_LIBS)

tests_test_edge_SOURCES = $(TEST_COMMON) tests/test_edge.c
tests_test_edge_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_edge_LDADD = $(CMOCKA_LIBS)

tests_test_guards_SOURCES = $(TEST_COMMON) tests/test_guards.c
tests_test_guards_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_guards_LDADD = $(CMOCKA_LIBS)

tests_test_topology_change_SOURCES = $(TEST_COMMON) tests/test_topology_change.c
tests_test_topology_change_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_topology_change_LDADD = $(CMOCKA_LIBS)

tests_test_timers_SOURCES = $(TEST_COMMON) tests/test_timers.c
tests_test_timers_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_timers_LDADD = $(CMOCKA_LIBS)

tests_test_p2p_SOURCES = $(TEST_COMMON) tests/test_p2p.c
tests_test_p2p_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_p2p_LDADD = $(CMOCKA_LIBS)

TEST_SYS = tests/sys_fake.c tests/sys_fake.h tests/stp_params.h hmac_md5.c \
	mstp.c mstp.h \
	driver_deps.c libnetlink.c

tests_test_bridge_track_SOURCES = $(TEST_SYS) bridge_track.c tests/test_bridge_track.c
tests_test_bridge_track_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_bridge_track_LDFLAGS = -Wl,--wrap=rtnl_talk,--wrap=open
tests_test_bridge_track_LDADD = $(CMOCKA_LIBS)

tests_test_brmon_SOURCES = tests/test_brmon.c tests/sys_fake.c tests/sys_fake.h \
	libnetlink.c
tests_test_brmon_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_brmon_LDFLAGS = -Wl,--wrap=rtnl_talk,--wrap=open
tests_test_brmon_LDADD = $(CMOCKA_LIBS)

tests_test_mstpctl_SOURCES = tests/test_mstpctl.c tests/ctl_fake.c tests/ctl_fake.h
tests_test_mstpctl_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_mstpctl_LDFLAGS = -Wl,--wrap=exit,--wrap=if_nametoindex
tests_test_mstpctl_LDADD = $(CMOCKA_LIBS)

tests_test_sim_rstp_ring_SOURCES = $(TEST_COMMON) tests/test_sim_rstp_ring.c
tests_test_sim_rstp_ring_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_sim_rstp_ring_LDADD = $(CMOCKA_LIBS)

tests_test_sim_dual_homed_SOURCES = $(TEST_COMMON) tests/test_sim_dual_homed.c
tests_test_sim_dual_homed_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_sim_dual_homed_LDADD = $(CMOCKA_LIBS)

tests_test_sim_line_SOURCES = $(TEST_COMMON) tests/test_sim_line.c
tests_test_sim_line_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_sim_line_LDADD = $(CMOCKA_LIBS)

tests_test_sim_stp_interop_SOURCES = $(TEST_COMMON) tests/test_sim_stp_interop.c
tests_test_sim_stp_interop_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS)
tests_test_sim_stp_interop_LDADD = $(CMOCKA_LIBS)

# ftest-sys: real mstpd and mstpctl against the kernel bridge, run by
# make check-sys (needs kernel >= 7.1 and user namespaces, or root)
SYS_TESTS = tests/sys/ftest_ring tests/sys/ftest_neighbour \
	tests/sys/ftest_ports tests/sys/ftest_access tests/sys/ftest_helper
EXTRA_PROGRAMS = $(SYS_TESTS)
SYS_LIB = tests/sys/lib/sys.c tests/sys/lib/sys.h tests/stp_params.h \
	libnetlink.c

tests_sys_ftest_ring_SOURCES = $(SYS_LIB) tests/sys/ftest_ring.c
tests_sys_ftest_ring_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS) \
	-I$(srcdir)/tests/sys/lib -I$(srcdir)/tests
tests_sys_ftest_ring_LDADD = $(CMOCKA_LIBS)

tests_sys_ftest_neighbour_SOURCES = $(SYS_LIB) tests/sys/ftest_neighbour.c
tests_sys_ftest_neighbour_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS) \
	-I$(srcdir)/tests/sys/lib -I$(srcdir)/tests
tests_sys_ftest_neighbour_LDADD = $(CMOCKA_LIBS)

tests_sys_ftest_ports_SOURCES = $(SYS_LIB) tests/sys/ftest_ports.c
tests_sys_ftest_ports_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS) \
	-I$(srcdir)/tests/sys/lib -I$(srcdir)/tests
tests_sys_ftest_ports_LDADD = $(CMOCKA_LIBS)

tests_sys_ftest_access_SOURCES = $(SYS_LIB) tests/sys/ftest_access.c
tests_sys_ftest_access_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS) \
	-I$(srcdir)/tests/sys/lib -I$(srcdir)/tests
tests_sys_ftest_access_LDADD = $(CMOCKA_LIBS)

tests_sys_ftest_helper_SOURCES = $(SYS_LIB) tests/sys/ftest_helper.c
tests_sys_ftest_helper_CFLAGS = $(CMOCKA_CFLAGS) $(mstpd_CFLAGS) \
	-I$(srcdir)/tests/sys/lib -I$(srcdir)/tests
tests_sys_ftest_helper_LDADD = $(CMOCKA_LIBS)

check-sys: mstpd mstpctl bridge-stp $(SYS_TESTS)
	@fail=0; for t in $(SYS_TESTS); do \
	  echo "== $$t"; \
	  MSTPD=$(abs_top_builddir)/mstpd MSTPCTL=$(abs_top_builddir)/mstpctl \
	  BRIDGE_STP=$(abs_top_builddir)/bridge-stp \
	  FTEST_LOGDIR=$(abs_top_builddir)/ftest-logs ./$$t || fail=1; \
	done; exit $$fail

# all ftest-sys tests as root in a disposable virtme-ng VM, including those
# that need the init network namespace (kernel STP helper)
VNG = vng
VNG_KERNEL = -r
check-sys-vm: mstpd mstpctl bridge-stp $(SYS_TESTS)
	$(VNG) $(VNG_KERNEL) --rwdir=$(abs_top_builddir) -- \
	  env FTEST_VM=1 $(MAKE) -C $(abs_top_builddir) check-sys

clean-local:
	rm -rf ftest-logs

.PHONY: check-sys check-sys-vm

EXTRA_DIST = tests/sys/fetch-kernel.sh tests/coverage_gate.py bridge-stp.in utils/ifupdown.sh.in utils/mstp_config_bridge.in \
	utils/mstpd.service.in utils/bash_completion utils/nm-dispatcher.in \
	README.md README.VLANs.md mstpd.spec autogen.sh

CLEANFILES = bridge-stp utils/ifupdown.sh utils/mstp_config_bridge \
	utils/mstpd.service utils/nm-dispatcher $(SYS_TESTS)
dist_utilsexec_SCRIPTS = utils/ifquery
dist_doc_DATA = LICENSE
utilsexec_SCRIPTS = utils/ifupdown.sh utils/mstp_config_bridge
dist_utilsexec_DATA = utils/mstpctl-utils-functions.sh
sbin_SCRIPTS = bridge-stp
dist_sysconf_DATA = bridge-stp.conf
dist_man_MANS = utils/mstpctl.8 utils/mstpctl-utils-interfaces.5

AM_DISTCHECK_CONFIGURE_FLAGS = --exec_prefix=$$dc_install_base \
	--libexecdir=$$dc_install_base/lib \
	--with-systemdunitdir=$$dc_install_base/usr/lib/systemd/system

all-local: bridge-stp utils/ifupdown.sh utils/mstp_config_bridge \
	utils/mstpd.service utils/nm-dispatcher

utilsexecdir=$(libexecdir)/mstpctl-utils
nmlibdir=$(prefix)/lib/NetworkManager/dispatcher.d

mstpdfile=$(sbindir)/mstpd
mstpctlfile=$(sbindir)/mstpctl
bridgestpfile=$(sbindir)/bridge-stp
mstpdpidfile=$(localstatedir)/run/mstpd.pid
bridgestpconffile=$(sysconfdir)/bridge-stp.conf
ifupdownfile=$(utilsexecdir)/ifupdown.sh
utilsfuncfile=$(utilsexecdir)/mstpctl-utils-functions.sh
configbridgefile=$(utilsexecdir)/mstp_config_bridge
ifqueryfile=$(utilsexecdir)/ifquery

mstpd_CFLAGS += -DMSTPD_PID_FILE='"$(mstpdpidfile)"'

# See https://www.gnu.org/savannah-checkouts/gnu/autoconf/manual/autoconf-2.69/html_node/Installation-Directory-Variables.html#index-sysconfdir-188
populate_template = sed \
	-e 's|@mstpdfile[@]|$(mstpdfile)|g' \
	-e 's|@bridgestpfile[@]|$(bridgestpfile)|g' \
	-e 's|@mstpdpidfile[@]|$(mstpdpidfile)|g' \
	-e 's|@mstpctlfile[@]|$(mstpctlfile)|g' \
	-e 's|@bridgestpconffile[@]|$(bridgestpconffile)|g' \
	-e 's|@ifupdownfile[@]|$(ifupdownfile)|g' \
	-e 's|@utilsfuncfile[@]|$(utilsfuncfile)|g' \
	-e 's|@configbridgefile[@]|$(configbridgefile)|g' \
	-e 's|@ifqueryfile[@]|$(ifqueryfile)|g'
bridge-stp utils/ifupdown.sh utils/mstp_config_bridge utils/mstpd.service utils/nm-dispatcher: Makefile
	rm -f $@ $@.tmp
	mkdir -p $(@D)
	srcdir=''; test -f ./$@.in || srcdir="$(srcdir)/"; \
	$(populate_template) $${srcdir}$@.in > $@.tmp
	chmod 755 $@.tmp
	mv $@.tmp $@
bridge-stp: $(srcdir)/bridge-stp.in
utils/ifupdown.sh: $(srcdir)/utils/ifupdown.sh.in
utils/mstp_config_bridge: $(srcdir)/utils/mstp_config_bridge.in
utils/nm-dispatcher: $(srcdir)/utils/nm-dispatcher.in

sbindest=$(DESTDIR)$(sbindir)
utilsdest=$(DESTDIR)$(utilsexecdir)
etcdest=$(DESTDIR)$(sysconfdir)
docdest=$(DESTDIR)$(docdir)
bashcompdest=$(DESTDIR)$(bashcompletiondir)
systemdunitdest=$(DESTDIR)$(systemdunitdir)
nmlibdest=$(DESTDIR)$(nmlibdir)

if ENABLE_INSTALL_IFUPDOWN_SCRIPTS
IFUPDOWN_SCRIPT_INSTALL_CMDS = \
	$(MKDIR_P) $(etcdest)/network/if-pre-up.d ; \
	ln -sf $(utilsexecdir)/ifupdown.sh $(etcdest)/network/if-pre-up.d/mstpctl ; \
	$(MKDIR_P) $(etcdest)/network/if-post-down.d ; \
	ln -sf $(utilsexecdir)/ifupdown.sh $(etcdest)/network/if-post-down.d/mstpctl
endif

install-exec-hook:
	ln -sf $(sbindir)/bridge-stp $(sbindest)/mstp_restart
	ln -sf $(sbindir)/bridge-stp $(utilsdest)/mstpctl_restart_config
	$(IFUPDOWN_SCRIPT_INSTALL_CMDS)
	$(MKDIR_P) $(bashcompdest)
	$(INSTALL_DATA) $(srcdir)/utils/bash_completion $(bashcompdest)/mstpctl
	if [ -n "$(systemdunitdir)" ]; then \
	  $(MKDIR_P) $(systemdunitdest) ; \
	  $(INSTALL_DATA) $(top_builddir)/utils/mstpd.service $(systemdunitdest) ; \
	fi
	if [ -d $(nmlibdir) ]; then \
	  $(MKDIR_P) $(nmlibdest) ; \
	  $(INSTALL_SCRIPT) $(top_builddir)/utils/nm-dispatcher $(nmlibdest)/45-mstpd ; \
	fi
	$(MKDIR_P) $(docdest)
	$(INSTALL_DATA) $(srcdir)/README.md $(docdest)/README
	$(INSTALL_DATA) $(srcdir)/README.VLANs.md $(docdest)/README.VLANs

uninstall-hook:
	-rm -f $(sbindest)/mstp_restart
	-rm -f $(utilsdest)/mstpctl_restart_config
	-rmdir $(utilsdest)
	-rm -f $(bashcompdest)/mstpctl
	-if [ -d $(etcdest)/network/if-pre-up.d ]; then \
	  rm -f $(etcdest)/network/if-pre-up.d/mstpctl ; \
	fi
	-if [ -d $(etcdest)/network/if-post-down.d ]; then \
	  rm -f $(etcdest)/network/if-post-down.d/mstpctl ; \
	fi
	-if [ -n "$(systemdunitdir)" ]; then \
	  rm -f $(systemdunitdest)/mstpd.service ; \
	fi
	-if [ -d $(nmlibdest) ]; then \
	  rm -f $(nmlibdest)/45-mstpd ; \
	fi
	-rm -f $(docdest)/README
	-rm -f $(docdest)/README.VLANs
	-rmdir $(docdest)

rpm: mstpd.spec
	Version="$$(perl -n -e 'if(/AC_INIT[^,]+,\s+\[([^]]+)\]/) \
	{ $$V=$$1; $$V=~s/-/_/g; print $$V; exit; }' configure.ac)" ; \
	[ -n "$$Version" ] || exit 3 ; SrcDir="$$(pwd)" ; \
	mkdir -p "../rpmbuild/SOURCES" && cd "../rpmbuild/SOURCES" && \
	git clone "$$SrcDir" "mstpd-$$Version" && \
	rm -rf "mstpd-$$Version/.git" && \
	tar -cvzf "mstpd-$$Version.tar.gz" "mstpd-$$Version" && \
	rm -rf "mstpd-$$Version" && \
	cd .. && mkdir -p SPECS && \
	cp "$$SrcDir/mstpd.spec" SPECS/mstpd.spec && \
	rpmbuild --define "_topdir $$(pwd)" -ba SPECS/mstpd.spec

mstpd.spec: configure.ac
	Version="$$(perl -n -e 'if(/AC_INIT[^,]+,\s+\[([^]]+)\]/) \
	{ $$V=$$1; $$V=~s/-/_/g; print $$V; exit; }' configure.ac)" ; \
	[ -n "$$Version" ] || exit 3 ; \
	perl -i -p -e 's/^(\s*Version:\s+).*$$/$${1}'"$$Version/" mstpd.spec
