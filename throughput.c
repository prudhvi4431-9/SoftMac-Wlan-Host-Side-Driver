#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>


unsigned long long read_counter(char *name)
{
    char path[100];
    unsigned long long value;

    sprintf(path,"/sys/class/net/wlan1/statistics/%s", name);

    FILE *fp = fopen(path, "r");

    if (fp == NULL)
	    return 0;

    fscanf(fp, "%llu", &bytes);
    fclose(fp);

    return value;
}

int main()
{
	unsigned long long tx1_bytes, tx2_bytes, rx1_bytes, rx2_bytes;
	unsigned long long tx1_packets, tx2_packets, rx1_packets, rx2_packets;

	while (1)
	{

		tx1_bytes = read_counter("tx_bytes");
		rx1_bytes = read_counter("rx_bytes");
		tx1_packets = read_counter("tx_packets");
		rx1_packets = read_counter("rx_packets");

		sleep(1);
		tx2_bytes = read_counter("tx_bytes");
		rx2_bytes = read_counter("rx_bytes");
		tx2_packets = read_counter("tx_packets");
		rx2_packets = read_counter("rx_packets");
		if((tx2_bytes-tx1_bytes)==0&&(rx2_bytes-rx1_bytes)==0)
			continue;
		if((tx2_packets-tx1_packets)!=(rx2_packets-rx1_packets))
			continue;
		printf("-----------------------------------------------------------------------\n");
		printf("TX packets: %lld | RX packets: %lld \n", tx2_packets-tx1_packets,rx2_packets-rx1_packets);
		printf("TX bits: %lld bps | RX bits: %lld bps\n",(tx2_bytes - tx1_bytes) * 8,(rx2_bytes - rx1_bytes) * 8.0);
		printf("TX bytes: %lld Bps | RX bytes: %lld Bps\n",(tx2_bytes - tx1_bytes) ,(rx2_bytes - rx1_bytes) );
		printf("TX ThroughPut: %.2f Mbps | RX ThroughPut: %.2f Mbps\n",(tx2_bytes - tx1_bytes) * 8.0 / 1000000,(rx2_bytes - rx1_bytes) * 8.0 / 1000000);
		printf("-----------------------------------------------------------------------\n");
	}

    return 0;
}



