
/* C runtime includes */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#if defined(USING_OS_FREERTOS)
/* FreeRTOS kernel includes. */
#include "FreeRTOS.h"
#include "task.h"
#endif /* defined(USING_OS_FREERTOS) */

#include "global.h"

/* lwIP core includes */
#include "lwip/opt.h"

#include "lwip/sys.h"
#include "lwip/timeouts.h"
#include "lwip/debug.h"
#include "lwip/stats.h"
#include "lwip/init.h"
#include "lwip/tcpip.h"
#include "lwip/netif.h"
#include "lwip/api.h"
#include "lwip/arch.h"

#include "lwip/tcp.h"
#include "lwip/udp.h"
#include "lwip/dns.h"
#include "lwip/dhcp.h"
#include "lwip/autoip.h"

/* lwIP netif includes */
#include "lwip/etharp.h"
#include "netif/ethernet.h"
#include "netifcfg.h"

/* include the port-dependent configuration */
#include "lwipcfg.h"

/* applications includes */

#if LWIP_HTTPD_APP
#if LWIP_HTTPD_APP_NETCONN
#include "apps/httpserver/httpserver-netconn.h"
#else
#include "lwip/apps/httpd.h"
#endif /* LWIP_HTTPD_APP_NETCONN */
#endif /* LWIP_HTTPD_APP */
#if LWIP_CHARGEN_APP
#include "apps/chargen/chargen.h"
#endif /* LWIP_CHARGEN_APP */
#if LWIP_LWIPERF_APP
#include "lwip/apps/lwiperf.h"
#endif /* LWIP_LWIPERF_APP */
#if LWIP_NETBIOS_APP
#include "lwip/apps/netbiosns.h"
#endif /* LWIP_NETBIOS_APP */
#if LWIP_SNTP_APP
#include "lwip/apps/sntp.h"
#endif /* LWIP_SNTP_APP */
#include "lwip/apps/mdns.h"
#if LWIP_NETIO_APP
#include "apps/netio/netio.h"
#endif /* LWIP_NETIO_APP */
#if LWIP_RTP_APP
#include "apps/rtp/rtp.h"
#endif /* LWIP_RTP_APP */
#if LWIP_SHELL_APP
#include "apps/shell/shell.h"
#endif /* LWIP_SHELL_APP */
#if LWIP_TCPECHO_APP
#if LWIP_TCPECHO_APP_NETCONN
#include "apps/tcpecho/tcpecho.h"
#else
#include "apps/tcpecho_raw/tcpecho_raw.h"
#endif /* LWIP_TCPECHO_APP_NETCONN */
#endif /* LWIP_TCPECHO_APP */
#if LWIP_UDPECHO_APP
#if LWIP_UDPECHO_APP_NETCONN
#include "apps/udpecho/udpecho.h"
#else
#include "apps/udpecho_raw/udpecho_raw.h"
#endif /* LWIP_UDPECHO_APP_NETCONN */
#endif /* LWIP_UDPECHO_APP */
#if LWIP_SOCKET_EXAMPLES_APP
#include "apps/socket_examples/socket_examples.h"
#endif /* LWIP_SOCKET_EXAMPLES_APP */
#if !NO_SYS
#include "apps/ccov/ccov.h"
#endif /* !NO_SYS */

#include "apps/netif_shutdown/netif_shutdown.h"

#if NO_SYS
/* ... then we need information about the timer intervals: */
#include "lwip/ip4_frag.h"
#include "lwip/igmp.h"
#endif /* NO_SYS */

#if defined(GMACIF_NUMBER)
#include "gmacif.h"
#else /* GMACIF_NUMBER */
#include "enetif.h"
#endif /* GMACIF_NUMBER */

#ifndef LWIP_INIT_COMPLETE_CALLBACK
#define LWIP_INIT_COMPLETE_CALLBACK 0
#endif /* LWIP_INIT_COMPLETE_CALLBACK */

/* network interfaces global variables */
struct netif network_interfaces[ETHIF_NUMBER];

/* dhcp struct for the ethernet netif */
#if LWIP_DHCP
struct dhcp netif_dhcp;
#endif /* LWIP_DHCP */

/* autoip struct for the ethernet netif */
#if LWIP_AUTOIP
struct autoip netif_autoip;
#endif /* LWIP_AUTOIP */

/* stores the tests start time, in seconds, in order to know how much time elapsed since the tests started */
#if defined(USING_RTD)
uint32 start_time = 0;
#else /* USING_RTD */
uint32_t start_time = 0;
#endif /* USING_RTD */

/* stores the maximum time the tests can run, in seconds, in order to know when to shutdown the stack  */
uint32 tests_timeout = 1200;

extern void sys_init(void);

#if defined(USING_OS_FREERTOS)
/*
 * Prototypes for the standard FreeRTOS application hook (callback) functions
 * implemented within this file.  See www.freertos.org/a00016.html .
 */
void vApplicationMallocFailedHook(void);
void vApplicationStackOverflowHook(TaskHandle_t pxTask, char *pcTaskName);

/* Priorities at which the tasks are created. */
#define mainQUEUE_SEND_TASK_PRIORITY         (tskIDLE_PRIORITY + 1)
#endif /* defined(USING_OS_FREERTOS) */

/*-----------------------------------------------------------*/



void start_example(void);

#if LWIP_INIT_COMPLETE_CALLBACK
/*
 * Callback invoked when the TCP/IP initialization is complete.
 */
void tcpip_init_complete_callback(void);
#endif /* LWIP_INIT_COMPLETE_CALLBACK */

/*-----------------------------------------------------------*/

#if LWIP_NETIF_STATUS_CALLBACK
static void
status_callback(struct netif *state_netif)
{
  if (netif_is_up(state_netif)) {
#if LWIP_IPV4
    /* status_callback UP, local interface IP is ip4addr_ntoa(netif_ip4_addr(state_netif)) */
#else
    /* status_callback UP */
#endif
#if LWIP_MDNS_RESPONDER
    mdns_resp_netif_settings_changed(state_netif);
#endif
  } else {
    /* status_callback DOWN */
  }
}
#endif /* LWIP_NETIF_STATUS_CALLBACK */

#if LWIP_NETIF_LINK_CALLBACK
static void
link_callback(struct netif *state_netif)
{
  if (netif_is_link_up(state_netif)) {
    /* link_callback UP */
  } else {
    /* link_callback DOWN */
  }
}
#endif /* LWIP_NETIF_LINK_CALLBACK */


/* This function initializes all network interfaces
 * Implements enetif_init_Activity
 */
static void interface_init(void)
{
  for(int i = 0; i < ETHIF_NUMBER; i++)
  {
#if LWIP_IPV4
    ip4_addr_t ipaddr, netmask, gw;
#endif /* LWIP_IPV4 */
#if LWIP_DHCP || LWIP_AUTOIP
    err_t err;
#endif /* LWIP_AUTOIP || LWIP_DHCP */

#if LWIP_IPV4
    ip4_addr_set_zero(&gw);
    ip4_addr_set_zero(&ipaddr);
    ip4_addr_set_zero(&netmask);
    /* network_interfaces[i] takes the IPV4 addresses from the respective configuration */
    if ((!netif_cfg[i]->has_dhcp) && (!netif_cfg[i]->has_auto_ip))
    {
      IP4_ADDR((&gw), netif_cfg[i]->gw[0], netif_cfg[i]->gw[1], netif_cfg[i]->gw[2], netif_cfg[i]->gw[3]);
      IP4_ADDR((&ipaddr), netif_cfg[i]->ip_addr[0], netif_cfg[i]->ip_addr[1], netif_cfg[i]->ip_addr[2], netif_cfg[i]->ip_addr[3]);
      IP4_ADDR((&netmask), netif_cfg[i]->netmask[0], netif_cfg[i]->netmask[1], netif_cfg[i]->netmask[2], netif_cfg[i]->netmask[3]);
    }
#endif /* LWIP_IPV4 */

#if NO_SYS
    netif_set_default(netif_add(&network_interfaces[i], &ipaddr, &netmask, &gw, NULL, ETHIF_INIT, netif_input));
#else /* NO_SYS */
    netif_set_default(netif_add(&network_interfaces[i], &ipaddr, &netmask, &gw, NULL, ETHIF_INIT, tcpip_input));
#endif /* NO_SYS */

#if LWIP_IPV6
    if (netif_cfg[i]->has_IPv6)
    {
      netif_create_ip6_linklocal_address(&network_interfaces[i], 1);

#if defined(PRINTF_SUPPORT) && PRINTF_SUPPORT !=0
    printf("ip6 linklocal address: ");
#endif /* PRINTF_SUPPORT */
    ip6_addr_debug_print(0xFFFFFFFFU & ~LWIP_DBG_HALT, netif_ip6_addr(&network_interfaces[i], 0));
    }
#endif /* LWIP_IPV6 */

#if LWIP_NETIF_STATUS_CALLBACK
    netif_set_status_callback(&network_interfaces[i], status_callback);
#endif /* LWIP_NETIF_STATUS_CALLBACK */

#if LWIP_NETIF_LINK_CALLBACK
    netif_set_link_callback(&network_interfaces[i], link_callback);
#endif /* LWIP_NETIF_LINK_CALLBACK */

#if LWIP_AUTOIP
    if (netif_cfg[i]->has_auto_ip)
    {
      autoip_set_struct(&network_interfaces[i], &netif_autoip);
    }
#endif /* LWIP_AUTOIP */

#if LWIP_DHCP
    if (netif_cfg[i]->has_dhcp)
    {
      dhcp_set_struct(&network_interfaces[i], &netif_dhcp);
    }
#endif /* LWIP_DHCP */
    netif_set_up(&network_interfaces[i]);
#if LWIP_DHCP
    if (netif_cfg[i]->has_dhcp)
    {
      err = dhcp_start((struct netif *)&network_interfaces[i]);
      LWIP_ASSERT("dhcp_start failed", err == (err_t)ERR_OK);
    }
#endif /* LWIP_DHCP */

#if LWIP_AUTOIP
    else if (netif_cfg[i]->has_auto_ip)
    {
      err = autoip_start(&network_interfaces[i]);
      LWIP_ASSERT("autoip_start failed", err == (err_t)ERR_OK);
    }
#endif /* LWIP_AUTOIP */
  }
}

#if LWIP_DNS_APP && LWIP_DNS
static void
dns_found(const char *name, const ip_addr_t *addr, void *arg)
{
  LWIP_UNUSED_ARG(arg);
#if PRINTF_SUPPORT
  printf("%s: %s\n", name, addr ? ipaddr_ntoa(addr) : "<not found>");
#else
  LWIP_UNUSED_ARG(name);
  LWIP_UNUSED_ARG(addr);
#endif
}

static void
dns_dorequest(void *arg)
{
  const char* dnsname = "3com.com";
  ip_addr_t dnsresp;
  LWIP_UNUSED_ARG(arg);

  if (dns_gethostbyname(dnsname, &dnsresp, dns_found, 0) == ERR_OK) {
    dns_found(dnsname, &dnsresp, 0);
  }
}
#endif /* LWIP_DNS_APP && LWIP_DNS */

#if LWIP_LWIPERF_APP
static void
lwiperf_report(void *arg, enum lwiperf_report_type report_type,
  const ip_addr_t* local_addr, u16_t local_port, const ip_addr_t* remote_addr, u16_t remote_port,
  u32_t bytes_transferred, u32_t ms_duration, u32_t bandwidth_kbitpsec)
{
  LWIP_UNUSED_ARG(arg);
  LWIP_UNUSED_ARG(local_addr);
  LWIP_UNUSED_ARG(local_port);

#if defined(PRINTF_SUPPORT) && PRINTF_SUPPORT !=0
  printf("IPERF report: type=%d, remote: %s:%d, total bytes: %lu, duration in ms: %lu, kbits/s: %lu\n",
    (int)report_type, ipaddr_ntoa(remote_addr), (int)remote_port, bytes_transferred, ms_duration, bandwidth_kbitpsec);
#else
  LWIP_UNUSED_ARG(report_type);
  LWIP_UNUSED_ARG(remote_addr);
  LWIP_UNUSED_ARG(remote_port);
  LWIP_UNUSED_ARG(bytes_transferred);
  LWIP_UNUSED_ARG(ms_duration);
  LWIP_UNUSED_ARG(bandwidth_kbitpsec);
#endif /* PRINTF_SUPPORT */
}
#endif /* LWIP_LWIPERF_APP */

#if LWIP_MDNS_RESPONDER && LWIP_HTTPD_APP
static void srv_txt(struct mdns_service *service, void *txt_userdata)
{
   err_t res = mdns_resp_add_service_txtitem(service, "path=/", 6);
   LWIP_ERROR("mdns add service txt failed\n", (res == (err_t)ERR_OK), return);
   LWIP_UNUSED_ARG(txt_userdata);
}
#endif

/* This function initializes applications
 * Implements apps_init_Activity
 */
static void
apps_init(void)
{
#if LWIP_DNS_APP && LWIP_DNS
  /* wait until the netif is up (for dhcp, autoip or ppp) */
  sys_timeout(5000, dns_dorequest, NULL);
#endif /* LWIP_DNS_APP && LWIP_DNS */

#if LWIP_CHARGEN_APP && LWIP_SOCKET
  chargen_init();
#endif /* LWIP_CHARGEN_APP && LWIP_SOCKET */

#if LWIP_NETBIOS_APP && LWIP_UDP
  netbiosns_init();
#ifndef NETBIOS_LWIP_NAME
#if LWIP_NETIF_HOSTNAME
  netbiosns_set_name(netif_default->hostname);
#else
  netbiosns_set_name("NETBIOSLWIPDEV");
#endif
#endif
#endif /* LWIP_NETBIOS_APP && LWIP_UDP */

#if LWIP_HTTPD_APP && LWIP_TCP
#if LWIP_HTTPD_APP_NETCONN
  http_server_netconn_init();
#else /* LWIP_HTTPD_APP_NETCONN */
  httpd_init();
#endif /* LWIP_HTTPD_APP_NETCONN */
#endif /* LWIP_HTTPD_APP && LWIP_TCP */

#if LWIP_MDNS_RESPONDER
  mdns_resp_init();
#if LWIP_NETIF_HOSTNAME
  (void)mdns_resp_add_netif(netif_default, netif_default->hostname, 3600);
#else
  (void)mdns_resp_add_netif(netif_default, "lwip", 3600);
#endif
#if LWIP_HTTPD_APP
  (void)mdns_resp_add_service(netif_default, "lwipweb", "_http", DNSSD_PROTO_TCP, (u16_t)HTTPD_SERVER_PORT, 3600, srv_txt, NULL);
#endif
#endif

#if LWIP_NETIO_APP && LWIP_TCP
  netio_init();
#endif /* LWIP_NETIO_APP && LWIP_TCP */

#if LWIP_RTP_APP && LWIP_SOCKET && LWIP_IGMP
  rtp_init();
#endif /* LWIP_RTP_APP && LWIP_SOCKET && LWIP_IGMP */

#if LWIP_SNTP_APP && LWIP_SOCKET
  sntp_init();
#endif /* LWIP_SNTP_APP && LWIP_SOCKET */

#if LWIP_SHELL_APP && LWIP_NETCONN
  shell_init();
#endif /* LWIP_SHELL_APP && LWIP_NETCONN */
#if LWIP_TCPECHO_APP
#if LWIP_NETCONN && LWIP_TCPECHO_APP_NETCONN
  tcpecho_init();
#else /* LWIP_NETCONN && LWIP_TCPECHO_APP_NETCONN */
  tcpecho_raw_init();
#endif
#endif /* LWIP_TCPECHO_APP && LWIP_NETCONN */
#if LWIP_UDPECHO_APP
#if LWIP_NETCONN && LWIP_UDPECHO_APP_NETCONN
  for(int i = 0; i < ETHIF_NUMBER; i++)
  {
    udpecho_init(&network_interfaces[i]);
  }
#else /* LWIP_NETCONN && LWIP_UDPECHO_APP_NETCONN */
  udpecho_raw_init();
#endif /* LWIP_NETCONN && LWIP_UDPECHO_APP_NETCONN */
#endif /* LWIP_UDPECHO_APP */
#if LWIP_LWIPERF_APP
  (void)lwiperf_start_tcp_server_default(lwiperf_report, NULL);
#endif
#if LWIP_SOCKET_EXAMPLES_APP && LWIP_SOCKET
  socket_examples_init();
#endif /* LWIP_SOCKET_EXAMPLES_APP && LWIP_SOCKET */

#if !NO_SYS
  /* Start code coverage thread */
  for(int i = 0; i < ETHIF_NUMBER; i++)
  {
    Coverage_init(&network_interfaces[i]);
  }
#endif /* !NO_SYS */

#ifdef LWIP_APP_INIT
  LWIP_APP_INIT();
#endif
}

/* This function initializes this lwIP test. When NO_SYS=1, this is done in
 * the main_loop context (there is no other one), when NO_SYS=0, this is done
 * in the tcpip_thread context */
static void
test_init(void* arg)
{
/* remove compiler warning */
#if NO_SYS
  LWIP_UNUSED_ARG(arg);
#else /* NO_SYS */
  sys_sem_t* init_sem = (sys_sem_t*)arg;
  LWIP_ASSERT("init_sem != NULL", init_sem != NULL);
#endif /* NO_SYS */

#if defined(USING_RTD)
  start_time = OsIf_GetMilliseconds();
#else /* USING_RTD */
  start_time = OSIF_GetMilliseconds();
#endif /* USING_RTD */
  start_time = start_time / (double)1000;

  /* init network interfaces */

  interface_init();

  /* init apps */
  apps_init();

#if !NO_SYS
  sys_sem_signal(init_sem);
#endif /* !NO_SYS */
}

volatile uint32_t tcp_rx_cunt = 0;
volatile uint32_t tcp_tx_cunt = 0;
volatile uint32_t scm_rx_cunt = 0;
volatile uint32_t scm_tx_cunt = 0;
volatile uint32_t scm_tx_cunt_dlc10 = 0;
volatile uint32_t ios_rcv_data = 0;
extern uint8_t callstate;
extern int SCM_START_FLAGE;

extern err_t etharp_add_static_entry(const ip4_addr_t *ipaddr, struct eth_addr *ethaddr);
void mainLoopTask(void* pvParameters)
{
  (void)pvParameters;

  /* initialize lwIP stack, network interfaces and applications */
#if !NO_SYS
  err_t err;
  sys_sem_t init_sem;

#if defined (CPU_MPC5777C)|| defined (CPU_MPC5746R)
#ifdef PIT_0
#define PIT PIT_0
#endif
    PIT->MCR &= (uint32_t)(~PIT_MCR_FRZ_MASK);/* stop the timer in debug workaround for compability on MPC5777C PIT timer*/
#endif

  err = sys_sem_new(&init_sem, 0);
  LWIP_ASSERT("failed to create init_sem", err == (err_t)ERR_OK);
  LWIP_UNUSED_ARG(err);
  tcpip_init(test_init, (void*)&init_sem);
  /* we have to wait for initialization to finish before
   * calling update_adapter()! */
  (void)sys_sem_wait(&init_sem);
  sys_sem_free(&init_sem);
#if (LWIP_SOCKET || LWIP_NETCONN) && LWIP_NETCONN_SEM_PER_THREAD
  netconn_thread_init();
#endif
#else /* !NO_SYS */
  sys_init();
  lwip_init();
  test_init(NULL);
#endif /* !NO_SYS */


#if LWIP_INIT_COMPLETE_CALLBACK
  tcpip_init_complete_callback();
#endif /* LWIP_INIT_COMPLETE_CALLBACK */
  LOCK_TCPIP_CORE();
	ip4_addr_t ipaddr;
	ipaddr.addr = 0x2B02A8C0;
	struct eth_addr ethaddr = {0x42,0x41,0x49,0x43,0x00,0x2B};
	etharp_add_static_entry(&ipaddr,&ethaddr);
	ipaddr.addr = 0x2002A8C0;
	ethaddr.addr[5] = 0x20;
	etharp_add_static_entry(&ipaddr,&ethaddr);
	ipaddr.addr = 0x3702A8C0;
		ethaddr.addr[5] = 0x37;
		etharp_add_static_entry(&ipaddr,&ethaddr);
		UNLOCK_TCPIP_CORE();
  /* MAIN LOOP for driver update (and timers if NO_SYS) */
  while (1) {
#if NO_SYS
    /* handle timers (already done in tcpip.c when NO_SYS=0) */
    sys_check_timeouts();
#else /* NO_SYS */
  sys_msleep(5000);
#endif /* NO_SYS */

#if defined(USING_RTD)
  uint32 time_now = OsIf_GetMilliseconds();
#else /* USING_RTD */
  uint32_t time_now = OSIF_GetMilliseconds();
#endif /* USING_RTD */
  time_now = time_now / (double)1000;

  /* If more than expected time passed during tests execution, shut down the stack */
  if (time_now - start_time >= tests_timeout)
  {
    for(int i = 0 ; i < ETHIF_NUMBER ; i++)
    {
      ETHIF_SHUTDOWN(&network_interfaces[i]);
    }

    end_tcpip_execution(NULL);
  }

  }

#if (LWIP_SOCKET || LWIP_NETCONN) && LWIP_NETCONN_SEM_PER_THREAD
  netconn_thread_cleanup();
#endif
  /* release the network interfaces... */
  for(int i = 0 ; i < ETHIF_NUMBER ; i++)
  {
    ETHIF_SHUTDOWN(&network_interfaces[i]);
  }
}

uint8_t tcp1_clear_flag = 0;
uint8_t tcp2_clear_flag  = 0;
int port = 28896;
#include "lwip/sockets.h"
int lwip_connect_tcp1 = -1;
int lwip_connect_tcp2 = -1;
int lwip_connect_icc = -1;
int lwip_connect_ios = -1;
extern uint8_t link_select;
//int g_app_connect_flag = 1;
void reset_connection(int *connection, int s)
{
    if (*connection == s)
    {
        *connection = -1;
    }
}
void tcp_connect_reset(int s)
{
    reset_connection(&lwip_connect_icc, s);
    reset_connection(&lwip_connect_ios, s);
}
#if 0
void tcp_select_auto_set()
{
	if((lwip_connect_icc == lwip_connect_tcp1) && (lwip_connect_tcp1 != -1))
	{
		lwip_connect_ios == lwip_connect_tcp2;
	}
	if((lwip_connect_icc == lwip_connect_tcp2) && (lwip_connect_tcp2 != -1))
	{
		lwip_connect_ios == lwip_connect_tcp1;
	}
}
#endif
void lwip_write_tcp(int tcp_handle,const void *data, int size)
{
	 tcp_tx_cunt +=size;

	 if(tcp_handle == 1)
	{
		if(lwip_connect_tcp1 < 0){
				return;
			}
			lwip_write(lwip_connect_tcp1,data,size);
	}
	 else if(tcp_handle == 2)
	{
		if(lwip_connect_tcp2 < 0){
				return;
			}
			lwip_write(lwip_connect_tcp2,data,size);
	 }
	 }

void tcp_send_to_icc(const void *data, int size)
{
	if(lwip_connect_icc < 0){
		return;
	}
#if SINGLE_LINK_FLAG//
	lwip_write(lwip_connect_tcp1,data,size);
#else
	lwip_write(lwip_connect_icc,data,size);
#endif
}
void tcp_send_to_ios(const void *data, int size)
{
	if(lwip_connect_ios < 0){
		return;
	}
	lwip_write(lwip_connect_ios,data,size);
}

int lwip_tcp_link1(void)
{
	return lwip_connect_tcp1;
}
int lwip_tcp_link2(void)
{
	return lwip_connect_tcp2;
}
int lwip_tcp_link(void)
{
	if(lwip_tcp_link1() > 0)
	{
		return lwip_connect_tcp1;
	}
	else if(lwip_tcp_link2() > 0)
	{
		return lwip_connect_tcp2;
	}
	else
	{
		return -1;
	}
}

#define TIMEOUT_MS 15000  // 设置超时时间为 15 秒
// 设置接收超时,在 recv() 或 recvfrom() 调用中，程序会等待指定的时间，
// 如果在超时时间内没有收到数据，操作会返回 -1，并设置 errno 为 EAGAIN 或 EWOULDBLOCK。
void set_recv_timeout(int sockfd, int timeout_ms) {
    struct timeval timeout;
    timeout.tv_sec = timeout_ms / 1000;        // 秒
    timeout.tv_usec = (timeout_ms % 1000) * 1000;  // 微秒

    // 设置接收超时
    if (setsockopt(sockfd, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout)) < 0) {
        m_printf("setsockopt failed: %d\r\n", errno);
    }
}

#include "eth_protocol.h"
extern void at_chup();
extern uint8_t linkchange_ctrl;
extern void SCM_UART_SEND(const char *buf, int len);
extern bool atdflag;
extern void UihFrameCreate(char *pBuffer, unsigned short usBufferLen);
extern uint8_t ethSelect;
static int s = -1;
struct sockaddr_in sin;
void sin_init()
{
	int sin_len;
	memset(&sin, 0, sizeof(sin));
	sin.sin_family=AF_INET;
	sin.sin_addr.s_addr=htonl(INADDR_ANY);
	sin.sin_port=htons(port);
	sin_len=sizeof(sin);

	s=socket(AF_INET,SOCK_STREAM,0);
	bind(s,(struct sockaddr *)&sin,sizeof(sin));
}
void sin_print(struct sockaddr_in client_addr,uint8_t tcp_connect)
{
	char *client_ip = inet_ntoa(client_addr.sin_addr);
	uint16_t client_port = ntohs(client_addr.sin_port);
	m_printf("Client(%d) IP = %s, Port = %d;\r\n",tcp_connect, client_ip, client_port);
}
extern uint8_t checklink();
uint32_t tcp_rcvtime1=0;
uint32_t tcp_rcvtime2=0;
void lwip_tcp2_Task(void* pvParameters)
{

//	char message[256];

//	lwip_listen(s,1);
	m_printf("\r\nwait tcp2 first connect...\r\n");
	lwip_connect_tcp2 = lwip_accept(s,(struct sockaddr *)&sin,sizeof(sin));
	set_recv_timeout(lwip_connect_tcp2, TIMEOUT_MS);
	sin_print(sin,2);
	m_printf("tcp2(%d) first connect success!\r\n",lwip_connect_tcp2);
	m_log("tcp2(%d) first connect success!\r\n",lwip_connect_tcp2);
//	set_recv_timeout(lwip_connect_tcp2, TIMEOUT_MS);
	uint8_t read_data[600] = {0};
	int ret = 0;
	while(1)
	{
		ret = lwip_read(lwip_connect_tcp2, read_data, 512);
		if(ret > 0)
		{
			if(eth_print_flage == 3)
			{
				uint32_t tcp_rcvtimenow=0;
				tcp_rcvtimenow = (uint32_t)xTaskGetTickCount();
//				m_printf("rcv_tcp2;\r\n");
				m_printf("2:%d\r\n",(tcp_rcvtimenow - tcp_rcvtime2));
				tcp_rcvtime2 = tcp_rcvtimenow;
			}
//			ethSelect = 2;
			ETH2_status_handle(read_data, ret,lwip_connect_tcp2);

		} else {
			if(checklink())
				{
//					Debug_Printf(PRINT_LEVEL_LOG, "link up\r\n");
//					m_log("rct0\r\n");
				}
			else
			{
				m_log("rct0\r\n");
			}
			if(ttMoudleState == TT_MOUDLE_ST_OK ||
	    			ttMoudleState == TT_MOUDLE_ST_OK_CFUN)
	    	{
	    		if(link_select == 3)//以焦点为准
	    		{
	    			//m_printf("\nETH disconnect,do tt_rst!\r\n");
	    		//tt_reset_flag = true;
	    	}
	    	}
	    	//添加app断开时断开通话
	    	if(1 == callstate)
	    	{
	    		if(((link_select == 1) &&(lwip_connect_icc == lwip_connect_tcp2))
						|| ((link_select == 3) && (lwip_connect_ios == lwip_connect_tcp2)))
				{
//				m_printf("\n**tcp disconnect,do clear!**\r\n");
					m_printf("\n**tcp%d(icc[%d],ios[%d]) disconnect,do clear!**\r\n",lwip_connect_tcp1,lwip_connect_icc,lwip_connect_ios);
					m_log("\n**tcp%d(icc[%d],ios[%d]) disconnect,do clear!**\r\n",lwip_connect_tcp1,lwip_connect_icc,lwip_connect_ios);
	//					UihFrameCreate("AT+CHUP\r\n", sizeof("AT+CHUP\r\n"));
						at_chup();
						vTaskDelay(20UL);
						for(uint8_t i=0;i<255;i++)
						{
							if(1 == callstate)//未结束则发
							{
								at_chup();
								vTaskDelay(20UL);
							}
							else//结束就不再发了
							{
								m_printf("i=%d\r\n",i);
								break;
							}
						}
						m_printf("\n**AT+CHUP down**\r\n");
			vTaskDelay(500UL);
			//			callstate = 0;
						linkchange_ctrl = 1;
						m_log("\n**AT+CHUP down**\r\n");
				}
	    	}
			
	    	if((link_select == 3) && (lwip_connect_ios == lwip_connect_tcp2))
			{
	    		link_select = 1;//焦点在ios且ios对应的车机app客户端断开时，自动将焦点切车机；
			}
			m_printf("\r\ntcp2 disconnect! ret=%d;\r\n",ret);
			if(lwip_connect_icc == lwip_connect_tcp2)
			{
				m_log("try tcp-icc;");
			}
			else if(lwip_connect_ios == lwip_connect_tcp2)
			{
				m_log("try tcp-ios;");
			}
			else
			{
			m_log("try rct2;");
			}
//			m_log("tcp2 disconnect!ret=%d;",ret);
			tcp_connect_reset(lwip_connect_tcp2);//清空
			m_printf("tcp2 start clear...\r\n");
			lwip_close(lwip_connect_tcp2);
			lwip_connect_tcp2 = -1;

			m_printf("tcp2 restart accept...\r\n");
			lwip_connect_tcp2 = lwip_accept(s,(struct sockaddr *)&sin,sizeof(sin));
		    if (lwip_connect_tcp2 < 0) {
		        m_printf("tcp2 reconnect failed!\r\n");
		    }
		    else
		    {
		    	// 设置接收超时
				set_recv_timeout(lwip_connect_tcp2, TIMEOUT_MS);
		    	m_printf("tcp2(%d) reconnect success!\r\n",lwip_connect_tcp2);
//		    	m_log("tcp2(%d) reconnect success!\r\n",lwip_connect_tcp2);
		    	sin_print(sin,2);
		    }
		}
		vTaskDelay(10);
}
}

extern bool tt_reset_flag;
extern uint8_t tt_rst_flag;
extern uint8_t link_select;
void lwip_Task(void* pvParameters)
{
	vTaskDelay(2000);
//	char message[256];
	m_printf("\r\nlwip initing...\r\n");
	sin_init();
	m_printf("lwip init success!\r\n");
	m_log("lwip init success!\r\n");
//	xTaskCreate(lwip_app_Task, "lwipappTask", configMINIMAL_STACK_SIZE*3, NULL, tskIDLE_PRIORITY + 2, NULL);

	lwip_listen(s,2);
//	lwip_listen(s,1);
	m_printf("wait tcp1 connect...\r\n");
	lwip_connect_tcp1 = lwip_accept(s,(struct sockaddr *)&sin,sizeof(sin));
	set_recv_timeout(lwip_connect_tcp1, TIMEOUT_MS);//设置超时
	sin_print(sin,1);
	m_printf("tcp1 connect success!\r\n");
	m_log("tcp1 connect success!\r\n");


	xTaskCreate(lwip_tcp2_Task, "lwipappTask", configMINIMAL_STACK_SIZE*4, NULL, tskIDLE_PRIORITY + 2, NULL);
	uint8_t read_data[600] = {0};
	int ret = 0;
	Debug_Printf(PRINT_LEVEL_LOG,"lwip_Task running. task name:%s\r\n",pcTaskGetName(NULL));
	while(1)
	{
		ret = lwip_read(lwip_connect_tcp1, read_data, 512);
		if(ret > 0)
		{
			if(eth_print_flage == 3)
			{
//				m_printf("rcv_tcp1;\r\n");
				uint32_t tcp_rcvtimenow=0;
				tcp_rcvtimenow = (uint32_t)xTaskGetTickCount();
				m_printf("1:%d\r\n",(tcp_rcvtimenow - tcp_rcvtime1));
				tcp_rcvtime1 = tcp_rcvtimenow;
			}
			ethSelect = 1;
			tcp_rx_cunt += ret;
//			if(SCM_START_FLAGE)
//			{
			ETH_status_handle(read_data, ret,lwip_connect_tcp1);
//			}

		} else {
			if(checklink())
				{
//					Debug_Printf(PRINT_LEVEL_LOG, "link up\r\n");
//					m_log("rct0\r\n");
				}
			else
			{
				m_log("rct0\r\n");
			}
	    	if(ttMoudleState == TT_MOUDLE_ST_OK ||
	    			ttMoudleState == TT_MOUDLE_ST_OK_CFUN)
	    	{
	    		if(link_select == 1)//以焦点为准
	    		{
	    			//m_printf("\nETH disconnect,do tt_rst!\r\n");
	    		//tt_reset_flag = true;
	    	}
	    	}
	    	//添加app断开时断开通话
	    	if(1 == callstate)
	    	{
#if SINGLE_LINK_FLAG
	    		if(link_select == 1)
#else
	    		if(((link_select == 1) &&(lwip_connect_icc == lwip_connect_tcp1))
	    				|| ((link_select == 3) && (lwip_connect_ios == lwip_connect_tcp1)))
#endif
	    		{

				m_printf("\n**tcp%d(icc[%d],ios[%d]) disconnect,do clear!**\r\n",lwip_connect_tcp1,lwip_connect_icc,lwip_connect_ios);
				m_log("\n**tcp%d(icc[%d],ios[%d]) disconnect,do clear!**\r\n",lwip_connect_tcp1,lwip_connect_icc,lwip_connect_ios);
//					UihFrameCreate("AT+CHUP\r\n", sizeof("AT+CHUP\r\n"));
					at_chup();
					vTaskDelay(20UL);
					for(uint8_t i=0;i<255;i++)
					{
						if(1 == callstate)//未结束则发
						{
							at_chup();
							vTaskDelay(20UL);
						}
						else//结束就不再发了
						{
							m_printf("i=%d\r\n",i);
							break;
						}
					}
					m_printf("\n**AT+CHUP down**\r\n");
			vTaskDelay(500UL);
		//			callstate = 0;
					linkchange_ctrl = 1;
					m_log("\n**AT+CHUP down**\r\n");
	    		}
	    	}
	    	if((link_select == 3) && (lwip_connect_ios == lwip_connect_tcp1))
			{
	    		link_select = 1;//焦点在ios且ios对应的车机app客户端断开时，自动将焦点切车机；
	    	}

			m_printf("\r\ntcp1 disconnect! ret=%d;\r\n",ret);
			if(lwip_connect_icc == lwip_connect_tcp1)
			{
				m_log("try tcp-icc;");
			}
			else if(lwip_connect_ios == lwip_connect_tcp1)
			{
				m_log("try tcp-ios;");
			}
			else
			{
			m_log("try rct1;");
			}
			tcp_connect_reset(lwip_connect_tcp1);
			m_printf("tcp1 start clear...\r\n");
			lwip_close(lwip_connect_tcp1);
			lwip_connect_tcp1 = -1;
			//lwip_listen(s,1);
			m_printf("tcp1 restart accept...\r\n");
			lwip_connect_tcp1 = lwip_accept(s,(struct sockaddr *)&sin,sizeof(sin));
			if (lwip_connect_tcp1 < 0) {
		        m_printf("tcp1 reconnect failed!\n");
		    }
		    else
			{
		    	// 设置接收超时
				set_recv_timeout(lwip_connect_tcp1, TIMEOUT_MS);
		    	m_printf("tcp1(%d) reconnect success!\r\n",lwip_connect_tcp1);
//		    	m_log("tcp1(%d) reconnect success!\r\n",lwip_connect_tcp1);
				sin_print(sin,1);
			}
		}
		vTaskDelay(10);
	}
}


#if defined(USING_OS_FREERTOS)
void vAssertCalled(uint32_t ulLine, const char * const pcFileName)
{
  /* Called if an assertion passed to configASSERT() fails.  See
  www.freertos.org/a00110.html#configASSERT for more information. */

#if defined(PRINTF_SUPPORT) && PRINTF_SUPPORT !=0
  printf("ASSERT! Line %d, file %s\r\n", ulLine, pcFileName);
#else
  /* Parameters are not used. */
  LWIP_UNUSED_ARG(ulLine);
  LWIP_UNUSED_ARG(pcFileName);
#endif /* PRINTF_SUPPORT */

  taskENTER_CRITICAL();
  {
    LWIP_ASSERT("configASSERT():", 0);
  }
  taskEXIT_CRITICAL();
}
/*-----------------------------------------------------------*/

void vApplicationMallocFailedHook(void)
{
  /* vApplicationMallocFailedHook() will only be called if
  configUSE_MALLOC_FAILED_HOOK is set to 1 in FreeRTOSConfig.h.  It is a hook
  function that will get called if a call to pvPortMalloc() fails.
  pvPortMalloc() is called internally by the kernel whenever a task, queue,
  timer or semaphore is created.  It is also called by various parts of the
  demo application.  If heap_1.c, heap_2.c or heap_4.c is being used, then the
  size of the heap available to pvPortMalloc() is defined by
  configTOTAL_HEAP_SIZE in FreeRTOSConfig.h, and the xPortGetFreeHeapSize()
  API function can be used to query the size of free heap space that remains
  (although it does not provide information on how the remaining heap might be
  fragmented).  See www.freertos.org/a00111.html for more
  information. */
  vAssertCalled(__LINE__, __FILE__);
}
/*-----------------------------------------------------------*/

void vApplicationStackOverflowHook(TaskHandle_t pxTask, char *pcTaskName)
{
  (void) pcTaskName;
  (void) pxTask;
  /* Run time stack overflow checking is performed if
  configCHECK_FOR_STACK_OVERFLOW is defined to 1 or 2.  This hook
  function is called if a stack overflow is detected.  This function is
  provided as an example only as stack overflow checking does not function
  when running the FreeRTOS Windows port. */
  vAssertCalled(__LINE__, __FILE__);
}

/* Dummy functions needed by FreeRTOS to avoid compiler error*/
void vMainConfigureTimerForRunTimeStats( void )
{
  ;
}
uint32_t ulMainGetRunTimeCounterValue( void )
{
  return 0UL;
}

#endif /* defined(USING_OS_FREERTOS) */
