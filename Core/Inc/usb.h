
#ifndef INC_USB_H_
#define INC_USB_H_

#include "main.h"
#include "usb_device.h"
#include "usbd_cdc_if.h"

void usb_rx(void);
void usb_tx(float);

#endif /* INC_USB_H_ */

