#ifndef ETH_H_
#define ETH_H_

typedef enum
{
	ETH_LINK_OK,
	ETH_LINK_DOWM
}ETH_LINK_STATUS;

void Eth_T_EnableIRQs(void);
void test_phy_init();
ETH_LINK_STATUS eth_link_check();

#endif
