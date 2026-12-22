#!/usr/bin/env python3

'''
Basic IPv4 router (static routing) in Python.
'''

import sys
import os
import time
from switchyard.lib.userlib import *
from switchyard.lib.packet import *
from switchyard.lib.address import *
from switchyard.lib.packet.util import *

class Router(object):
    def __init__(self, net):
        self.net = net
        # other initialization stuff here

        self.arp_cache={}
        log_info("pre-filling ARP cache with router's interface info...")
        for iface in self.net.interfaces():
            for ip_obj in iface.ipaddrs:
                self.arp_cache[ip_obj.ip]=iface.ethaddr

        log_info(f"ARP cache initialized: {self.arp_cache}")


    def router_main(self):    
        '''
        Main method for router; we stay in a loop in this method, receiving
        packets until the end of time.
        '''
        while True:
            gotpkt = True
            try:
                # this router waits for a second to receive packets
                # if no packet arrives in a second, NoPackets except occurs
                timestamp,dev,pkt = self.net.recv_packet(timeout=1.0)
            except NoPackets:
                log_info("No packets available in recv_packet")
                gotpkt = False
            except Shutdown:
                log_info("Got shutdown signal")
                break

            if gotpkt:
                log_info("Got a packet: {}".format(str(pkt)))

                arp_header=pkt.get_header(Arp)
                if arp_header is None or arp_header.operation != ArpOperation.Request:
                    log_info("Packet is not an ARP Request, dropping.")
                    continue

                target_ip_asked=arp_header.targetprotoaddr
                log_info(f"Received ARP Request for IP {target_ip_asked}")
                sender_ip=arp_header.senderprotoaddr
                sender_mac=arp_header.senderhwaddr

                self.arp_cache[sender_ip]=sender_mac
                log_info(f"Updated cache: {sender_ip} -> {sender_mac}")

                mac_addr_found=self.arp_cache.get(target_ip_asked)
            

                if mac_addr_found is None:
                    log_info(f"Target IP {target_ip_asked} is not one of my cache,dropping.")
                    continue

            
                log_info(f"Found in cache: {target_ip_asked} -> {mac_addr_found}")

                reply_packet=create_ip_arp_reply(
                        srchw=mac_addr_found,
                        srcip=arp_header.targetprotoaddr,
                        dsthw=arp_header.senderhwaddr,
                        targetip=arp_header.senderprotoaddr
                        )
                log_info(f"Sending ARP Reply: {reply_packet} out {dev}")
                self.net.send_packet(dev,reply_packet)




def main(net):
    '''
    Main entry point for router.  Just create Router
    object and get it going.
    '''
    r = Router(net)
    r.router_main()
    net.shutdown()
