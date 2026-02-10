#include <stdio.h>
#include <string.h>
#include <stdint.h>

#define MAX_Entry 100
#define PUBLIC_IP "1.2.3.5"
#define Starting_Port 50000

// Struct definition
typedef struct {
    char source_ip[16];
    uint16_t source_port;
    char dest_ip[16];
    uint16_t dest_port;
    uint16_t t_source_port;
    char protocol[8];
    int is_active; 
} NATEntry;

NATEntry nat_table[MAX_Entry];
uint16_t next_port = Starting_Port;

// Outbound: Private -> Public
void outbound(char* sip, char* dip, uint16_t sport, uint16_t dport, char* proto){
    // 1. Check if table has this device + port mapping
    for (int i = 0; i < MAX_Entry; i++){
        //so i was using strcmp for ints here :(
        if (nat_table[i].is_active && 
            strcmp(nat_table[i].source_ip, sip) == 0 && 
            nat_table[i].source_port == sport) {
            
            printf("Existing session: %s:%d => using port %d\n", sip, sport, nat_table[i].t_source_port);
            return;
        }
    }
    
    // 2. Create a new mapping
    for (int i = 0; i < MAX_Entry; i++){
        if (!nat_table[i].is_active) {
            strcpy(nat_table[i].source_ip, sip);
            strcpy(nat_table[i].dest_ip, dip);
            
            // and strcpy for ints here :(
            nat_table[i].source_port = sport;
            nat_table[i].dest_port = dport;
            strcpy(nat_table[i].protocol, proto);
            
            nat_table[i].t_source_port = next_port++; 
            nat_table[i].is_active = 1; 
            
            printf("New mapping %s:%d mapped to %s:%d (public port)\n", 
                    sip, sport, PUBLIC_IP, nat_table[i].t_source_port);
            return;
        }
    }
}

// Inbound: Public -> Private
void inbound(char* sip, char* dip, uint16_t sport, uint16_t dport, char* proto){
    for(int i = 0; i < MAX_Entry; i++){
        if(nat_table[i].is_active && 
           nat_table[i].t_source_port == dport && 
           strcmp(nat_table[i].protocol, proto) == 0){
            
            printf("Match is found, port %d maps back to device %s:%d\n", 
                    dport, nat_table[i].source_ip, nat_table[i].source_port);
            return;
        }
    }
    printf("No match, packet at port %d will be dropped \n", dport);
}

int main() {
    for(int i = 0; i < MAX_Entry; i++){
        nat_table[i].is_active = 0;
    }

    printf("OUTBOUND TRAFFIC\n");
    outbound("192.168.1.5", "8.8.8.8", 1024, 443, "TCP"); 
    outbound("192.168.1.10", "8.8.8.8", 1024, 443, "TCP"); 
    
    printf("\nINBOUND TRAFFIC\n");
    inbound("8.8.8.8", PUBLIC_IP, 443, 50000, "TCP"); 
    inbound("8.8.8.8", PUBLIC_IP, 443, 50001, "TCP"); 
    inbound("9.9.9.9", PUBLIC_IP, 1234, 9999, "TCP");
    
    return 0;
    // lets try again
    
    // it works now! this is my implementation of NAT in c
    
    
}