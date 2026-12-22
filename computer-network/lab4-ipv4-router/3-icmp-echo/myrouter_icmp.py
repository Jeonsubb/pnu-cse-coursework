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

        #Table
        self.forwarding_table=[]
        self.initialize_routing_table('forwarding_table.txt')

        
        self.arp_cache={}
        log_info("pre-filling ARP cache with router's interface info...")
        for iface in self.net.interfaces():
            for ip_obj in iface.ipaddrs:
                self.arp_cache[ip_obj.ip]=iface.ethaddr

        log_info(f"ARP cache initialized: {self.arp_cache}")

    def initialize_routing_table(self,in_file):
        filepath='./' + in_file

        #file x
        if os.path.isfile(filepath) is False:
            with open(filepath,'w') as out_file:
                out_file.write('192.168.100.0 255.255.255.252 192.168.100.1 router-eth0\n')
                
                out_file.write('192.168.200.0 255.255.255.252 192.168.200.1 router-eth1\n')
                out_file.write('10.1.1.0 255.255.255.252 10.1.1.1 router-eth2\n')
        
        with open(filepath,'r') as src_file:
            for line in src_file:
                this_entry=line.split()
                if len(this_entry)==4:
                    self.forwarding_table.append(this_entry)

        log_info(f"Forwarding table initialized: {self.forwarding_table}")

    def lookup_forwarding_table(self,dest_ip):
        best_match=None
        max_prefix_len=-1

        for entry in self.forwarding_table:
            network_addr_str=entry[0]
            subnet_mask_str=entry[1]
            next_hop_ip_str=entry[2]
            interface_name=entry[3]

            prefix=IPv4Network(f"{network_addr_str}/{subnet_mask_str}")

            if dest_ip in prefix:
                if prefix.prefixlen > max_prefix_len:
                    max_prefix_len=prefix.prefixlen
                    best_match=(next_hop_ip_str,interface_name)
        return best_match

    def get_mac_address_via_arp(self,target_ip):
        
        log_info(f"Receiving MAC for {target_ip} via  ARP broadcasting...")

        sorted_interfaces=sorted(self.net.interfaces(),key=lambda i: i.name)

        for iface in sorted_interfaces:
            if len(iface.ipaddrs)==0:
                continue
            sender_ip=list(iface.ipaddrs)[0].ip
           # sender_ip=iface.ipaddrs[0]
            arp_req=create_ip_arp_request(iface.ethaddr,sender_ip,target_ip)

            log_info(f"Sending ARP for {target_ip} on {iface.name}")
            self.net.send_packet(iface.name,arp_req)

            try:
                timestamp,dev,pkt=self.net.recv_packet(timeout=0.5)

                arp=pkt.get_header(Arp)
                if arp is not None and arp.operation==ArpOperation.Reply:
                    if arp.senderprotoaddr==target_ip:
                        log_info(f"ARP Reply received! {target_ip} is at {arp.senderhwaddr}")

                        self.arp_cache[target_ip]=arp.senderhwaddr
                        return arp.senderhwaddr
            except NoPackets:
                pass
        return None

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
                log_info(f"Got a packet: {pkt} on dev {dev}")


                arp_header=pkt.get_header(Arp)
                ip_header=pkt.get_header(IPv4)

                if arp_header is not None:
                    self.arp_cache[arp_header.senderprotoaddr]=arp_header.senderhwaddr
                    
                    if arp_header.operation == ArpOperation.Request:
                        target_ip=arp_header.targetprotoaddr
                        mac_addr_found=self.arp_cache.get(target_ip)

                        if mac_addr_found is not None:
                            log_info(f"Found {target_ip} in cache (or it's my IP), sending Reply.")
                            reply=create_ip_arp_reply(mac_addr_found, arp_header.senderhwaddr,target_ip,arp_header.senderprotoaddr)
                            self.net.send_packet(dev,reply)
                        else:
                            log_info(f"Target {target_ip} not in cache, ignoring.")
                    continue
                      # for iface in self.net.interfaces():
                       #     is_my_ip=False
                        #    for addr in iface.ipaddrs:
                         #       if addr.ip==target_ip:
                          #          is_my_ip=True
                           #         break

                            #if is_my_ip:
                             #   log_info(f"Generating ARP Reply for {target_ip} on {iface.name}")
                              #  reply=create_ip_arp_reply(iface.ethaddr, arp_header.senderhwaddr,target_ip,arp_header.senderprotoaddr)
                               # self.net.send_packet(dev,reply)
                                #break
                   # continue
                if ip_header is not None:
                    dst_ip=ip_header.dst
                    is_for_me=False
                    for iface in self.net.interfaces():
                        for addr in iface.ipaddrs:
                            if addr.ip==dst_ip:
                                is_for_me=True
                                break
                        if is_for_me:
                            break

                            
                       # if dst_ip in iface.ipaddrs:
                       #     is_for_me=True
                       #     break
                    if is_for_me:
                        icmp_header=pkt.get_header(ICMP)
                        if icmp_header is not None and icmp_header.icmptype == ICMPType.EchoRequest:
                            log_info("Received ICMP Echo Request for me. Generating Reply...")
                            echo_req=icmp_header.icmpdata
                            echo_reply=ICMPEchoReply()
                            echo_reply.data=echo_req.data
                            echo_reply.sequence=echo_req.sequence
                            echo_reply.identifier=echo_req.identifier

                            icmp_reply=ICMP()
                            icmp_reply.icmptype=ICMPType.EchoReply
                            icmp_reply.icmpcode=0
                            #ICMPCode.EchoReply
                            icmp_reply.icmpdata=echo_reply

                            ip_reply=IPv4()
                            ip_reply.src=dst_ip
                            ip_reply.dst=ip_header.src
                            ip_reply.protocol=IPProtocol.ICMP
                            ip_reply.ttl=32

                            match=self.lookup_forwarding_table(ip_reply.dst)
                            if match is None:
                                log_info("No route back to sender, dropping ICMP reply.")
                                continue

                            

                            next_hop_ip_str,out_intf_name=match
                            next_hop_ip=IPv4Address(next_hop_ip_str)

                            dst_mac=self.arp_cache.get(next_hop_ip)

                            if dst_mac is None:
                                dst_mac=self.get_mac_address_via_arp(next_hop_ip)

                            if dst_mac is None:
                                log_info(f"ARP failed for {next_hop_ip}, dropping packet.")
                                continue

                            out_intf=self.net.interface_by_name(out_intf_name)
                            eth_reply=Ethernet()
                            eth_reply.src=out_intf.ethaddr
                            eth_reply.dst=dst_mac
                            eth_reply.ethertype=EtherType.IP

                            final_pkt=eth_reply+ip_reply+icmp_reply
                            log_info(f"Sending ICMP Reply to {ip_reply.dst} via {out_intf_name}")
                            self.net.send_packet(out_intf_name,final_pkt)
                        else:
                            log_info("Packet for me (not ICMP Echo), dropping.")
                        continue

                    ip_header.ttl-=1
                    if ip_header.ttl<=0:
                        log_info("TTL expired, dropping.")
                        continue

                    match=self.lookup_forwarding_table(dst_ip)
                    if match is None:
                        log_info("No matching entry, dropping.")
                        continue
                    next_hop_ip_str, out_intf_name=match
                    next_hop_ip=IPv4Address(next_hop_ip_str)

                    dst_mac=self.arp_cache.get(next_hop_ip)
                    if dst_mac is None:
                        dst_mac = self.get_mac_address_via_arp(next_hop_ip)
                    if dst_mac is None:
                        log_info(f"ARP failed for {next_hop_ip}, dropping packet.")
                        continue
                

                    out_intf=self.net.interface_by_name(out_intf_name)

                    pkt[Ethernet].src=out_intf.ethaddr
                    pkt[Ethernet].dst=dst_mac

                    log_info(f"Forwarding packet to {dst_ip} via {out_intf_name} (NextHop: {next_hop_ip}, MAC: {dst_mac})")
                    self.net.send_packet(out_intf_name,pkt)
                    continue

                      #  sender_ip=arp_header.senderprotoaddr
                      #  sender_mac=arp_header.senderhwaddr

                      #  log_info(f"Received ARP Request for {target_ip_asked} from {sender_ip}")
                        
                      #  self.arp_cache[sender_ip]=sender_mac
                      #  log_info(f"Updated cache: {sender_ip} -> {sender_mac}")

                    # mac_addr_found=self.arp_cache.get(target_ip_asked)
            

#                if mac_addr_found is None:
 #                   log_info(f"Target IP {target_ip_asked} is not one of my cache,dropping.")
  #              else:
  #                  log_info(f"Found in cache: {target_ip_asked} -> {mac_addr_found}")

  #                  reply_packet=create_ip_arp_reply(
  #                      srchw=mac_addr_found,
  #                      srcip=arp_header.targetprotoaddr,
  #                      dsthw=arp_header.senderhwaddr,
  #                      targetip=arp_header.senderprotoaddr
  #                      )
  #                  log_info(f"Sending ARP Reply: {reply_packet} out {dev}")
  #                  self.net.send_packet(dev,reply_packet)
  #          continue

 #       if ip_header is not None:
  #          dst_ip=ip_header.dst
  #          log_info(f"IPv4 Packet received. Dest: {dst_ip}")

  #          is_for_me=False
  #          for iface in self.net.interfaces():
  #              if dst_ip in iface.ipaddrs:
  #                  is_for_me=True
  #                  break

  #          if is_for_me:
  #              log_info(f"Packet for router itself ({dst_ip}), dropping.")
  #              continue

  #          match=self.lookup_forwarding_table(dst_ip)

  #          if match:
  #              next_hop, out_intf=match
  #              log_info(f"Lookup Success! Next hop: {next_hop}, Interface: {out_intf}")
  #          else:
  #              log_info(f"No matching entry for {dst_ip},dropping.")
  #          continue

  #      log_info("Packet is neither ARP nor IPv4, dropping.")





def main(net):
    '''
    Main entry point for router.  Just create Router
    object and get it going.
    '''
    r = Router(net)
    r.router_main()
    net.shutdown()
