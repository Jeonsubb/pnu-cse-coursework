'''
Ethernet learning switch in Python.

Note that this file currently has the code to implement a "hub"
in it, not a learning switch.  (I.e., it's currently a switch
that doesn't learn.)
'''
import time
from switchyard.lib.userlib import *

def main(net):
    my_interfaces = net.interfaces() 
    mymacs = [intf.ethaddr for intf in my_interfaces]

    forwarding_table = {} #MAC, port
    
    TIMEOUT=10.0
    
    while True:
        try:
            timestamp,input_port,packet = net.recv_packet()
        except NoPackets:
            continue
        except Shutdown:
            return

        log_info("In {} received packet {} on {}".format(net.name, packet, input_port))
        
        current_time = time.time()

        expired_macs=[]
        for mac,data in forwarding_table.items():
            if current_time - data['timestamp']>TIMEOUT:
                expired_macs.append(mac)
                log_info(f"Entry for {mac} on port {data['port']} expired.")

        for mac in expired_macs:
            del forwarding_table[mac]
            log_info(f"Removed expired entry for {mac}.")

        eth_header = packet[0]
        src_mac = eth_header.src
        dst_mac = eth_header.dst
        
        if src_mac in forwarding_table:
            entry=forwarding_table[src_mac]
            if entry['port'] != input_port:
                entry['port'] = input_port
                log_info(f"Updated port for {src_mac}: now on {input_port}")
            entry['timestamp']=current_time
            log_info(f"Refreshed timestamp for {src_mac}")
        else:
            forwarding_table[src_mac]={'port': input_port,'timestamp': current_time}
            log_info(f"Added new entry: {src_mac} -> {input_port}")

        
    
        if dst_mac in mymacs:
            log_info(f"Packet for me ({dst_mac}), dropping.")
            continue

        broadcast_addr = EthAddr("ff:ff:ff:ff:ff:ff")

        if dst_mac in forwarding_table and dst_mac != broadcast_addr:
            output_port = forwarding_table[dst_mac]['port']

            log_info(f"Destination {dst_mac} known -> {output_port}. Forwarding.")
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
