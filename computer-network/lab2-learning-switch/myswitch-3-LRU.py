'''
Ethernet learning switch in Python.

Note that this file currently has the code to implement a "hub"
in it, not a learning switch.  (I.e., it's currently a switch
that doesn't learn.)
'''
from switchyard.lib.userlib import *
from collections import OrderedDict

def main(net):
    my_interfaces = net.interfaces() 
    mymacs = [intf.ethaddr for intf in my_interfaces]

    forwarding_table = OrderedDict()
    MAX_TABLE_SIZE=2

    while True:
        try:
            timestamp,input_port,packet = net.recv_packet()
        except NoPackets:
            continue
        except Shutdown:
            return

        log_info("In {} received packet {} on {}".format(net.name, packet, input_port))
        
        eth_header = packet[0]
        src_mac = eth_header.src
        dst_mac = eth_header.dst
        
        if src_mac in forwarding_table:
            if forwarding_table[src_mac] != input_port:
                forwarding_table[src_mac]=input_port
                log_info(f"Updated port for {src_mac}: now on {input_port}")

        else:
            log_info(f"Learning new src {src_mac}")
            if len(forwarding_table) >= MAX_TABLE_SIZE:
                lru_mac,lru_port = forwarding_table.popitem(last=False)
                log_info(f"Table full. Removed LRU entry: {lru_mac} -> {lru_port}")

            forwarding_table[src_mac] = input_port
            log_info(f"Added new entry: {src_mac} -> {input_port}")

        if dst_mac in mymacs:
            log_info(f"Packet for me ({dst_mac}), dropping.")
            continue

        broadcast_addr = EthAddr("ff:ff:ff:ff:ff:ff")

        if dst_mac in forwarding_table and dst_mac != broadcast_addr:
            output_port = forwarding_table[dst_mac]
            forwarding_table.move_to_end(dst_mac)
            log_info(f"Destination {dst_mac} known -> {output_port}.Marked as MRU.  Forwarding.")
            net.send_packet(output_port, packet)
        else:
            if dst_mac == broadcast_addr:
                log_info(f"Broadcast packet. Flooding.")
            else:
                log_info(f"Destination {dst_mac} unknown. Flooding.")

            for intf in my_interfaces:
                if input_port != intf.name:
                    log_info("Flooding packet {} to {}".format(packet, intf.name))
                    # the received packet will be sent out to all the rest ports
                    # except the port to which this packet is arrived
                    net.send_packet(intf.name, packet)
    net.shutdown()
