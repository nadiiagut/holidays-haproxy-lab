#!/usr/bin/env perl

use strict;
use warnings;
use IO::Socket::INET;
use File::Path qw(make_path);
use File::Spec;

# Simple HAProxy config generator for lab/testing purposes.
# - Writes a minimal haproxy.cfg
# - Tries to bind to the configured listen address/port to simulate HAProxy startup
#   (so that LD_PRELOAD fake_sockets.so can be used to inject bind() behavior).

my $base_dir = $ENV{HAPROXY_BASE_DIR} || 'haproxy_lab';
my $cfg_dir  = File::Spec->catdir($base_dir, 'etc', 'haproxy');
my $cfg_file = File::Spec->catfile($cfg_dir, 'haproxy.cfg');

my $bind_addr = $ENV{HAPROXY_BIND_ADDR} || '127.0.0.1';
my $bind_port = $ENV{HAPROXY_BIND_PORT} || 8080;

make_path($cfg_dir) unless -d $cfg_dir;

open my $fh, '>', $cfg_file or die "Cannot open $cfg_file for writing: $!\n";

print $fh <<"EOF";
global
    daemon
    maxconn 256

defaults
    mode http
    timeout connect 5000ms
    timeout client  50000ms
    timeout server  50000ms

frontend http-in
    bind ${bind_addr}:${bind_port}
    default_backend servers

backend servers
    server server1 127.0.0.1:9000 maxconn 32
EOF

close $fh or die "Cannot close $cfg_file: $!\n";

# Simulate HAProxy trying to bind to the configured port
my $sock = IO::Socket::INET->new(
    LocalAddr => $bind_addr,
    LocalPort => $bind_port,
    Proto     => 'tcp',
    Listen    => 1,
    ReuseAddr => 1,
);

if (!$sock) {
    my $err = $!;
    print STDERR "ERROR: failed to bind to ${bind_addr}:${bind_port} - $err\n";
    exit 1;
}

print "haproxy.cfg generated at $cfg_file and bind succeeded on ${bind_addr}:${bind_port}\n";
exit 0;
