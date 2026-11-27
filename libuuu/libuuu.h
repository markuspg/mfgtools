/*
* Copyright 2018 NXP.
*
* Redistribution and use in source and binary forms, with or without modification,
* are permitted provided that the following conditions are met:
*
* Redistributions of source code must retain the above copyright notice, this
* list of conditions and the following disclaimer.
*
* Redistributions in binary form must reproduce the above copyright notice, this
* list of conditions and the following disclaimer in the documentation and/or
* other materials provided with the distribution.
*
* Neither the name of the NXP Semiconductor nor the names of its
* contributors may be used to endorse or promote products derived from this
* software without specific prior written permission.
*
* THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
* AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
* IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
* ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
* LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
* CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
* SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
* INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
* CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
* ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
* POSSIBILITY OF SUCH DAMAGE.
*
*/
#ifndef __libuuu___
#define __libuuu___

#include <stdint.h>
#include <stddef.h>

#ifdef __cplusplus
#define EXT extern "C"
#else
#define EXT
#endif

/**
 * Get Last error string
 * @return last error string
*/
EXT const char * uuu_get_last_err_string();

/**
* Get Last error code
* @return last error code
*/
EXT int uuu_get_last_err();

EXT const char * uuu_get_version_string();

/**
 * 1.0.1
 * bit[31:24].bit[23:12].bit[11:0]
 */

EXT int uuu_get_version();



/**
 * @brief Data structure for storing information that shall be sent as
 * notification to all registered subscribers
 */
struct uuu_notify
{
	enum NOTIFY_TYPE
	{
		//! The total number of commands being executed (`total` is set to the
		//! number of commands)
		NOTIFY_CMD_TOTAL,
		//! A command started execution (`str` is set to the command's name)
		NOTIFY_CMD_START,	/* str is command name*/
		//! Command execution ended (`status` is set to `0` on success, any
		//! other value on failure)
		NOTIFY_CMD_END,	    /* status show command finish status. 0 is success. Other failure.*/
		//! Index of a command in a command list about to be executed (`index`
		//! is set accordingly)
		NOTIFY_CMD_INDEX,   /*Current running command index*/

		//! Textual information from a command (`str` contains the information)
		NOTIFY_CMD_INFO,	/* Status info string */

		//! Unused
		NOTIFY_PHASE_TOTAL,
		//! Unused
		NOTIFY_PHASE_INDEX, /*Current running phase*/

		//! The entire size of a transfer (`total` is set to the total size)
		NOTIFY_TRANS_SIZE,  /*Total size*/
		//! The current offset/progress of the transfer (`index` or `total` are
		//! set to the current progress)
		NOTIFY_TRANS_POS,   /*Current finished transfer pos*/

		//! A USB device is being waited for (`str` is set to a descriptive
		//! message)
		NOTIFY_WAIT_FOR,
		//! A USB device has been attached (`str` contains the device's path)
		NOFITY_DEV_ATTACH,

		//! Decompression of a file started (`str` is set to the compressed
		//! file's name)
		NOTIFY_DECOMPRESS_START,
		//! Size of the file being decompressed (`total` is set to the size)
		NOTIFY_DECOMPRESS_SIZE,
		//! The position in the file being decompressed (`index` is set to the
		//! position)
		NOTIFY_DECOMPRESS_POS, 

		//! A HTTP download started (`str` is set to the host)
		NOTIFY_DOWNLOAD_START,
		//! A HTTP download ended (`str` is set to the host)
		NOTIFY_DOWNLOAD_END,
		//! A thread for the execution of USB commands exited (nothing is set)
		NOTIFY_THREAD_EXIT,

		//! The _Done_ command runs (`nothing` is set)
		NOTIFY_DONE,
	};

	//! The type of the notification
	NOTIFY_TYPE type;
	//! The id of the thread sending the notification
	uint64_t id;
	//! Timestamp of the notification submission time (mostly concides with its
	//! creation time)
	uint64_t timestamp;
	union
	{
		int status;
		size_t index;
		size_t total;
		char *str;
	};
};

/**
 * @brief Method which is to be called upon notifications
 * @param[in] notifctn The notification which got send
 * @param[in] data Optional additional data
 */
typedef int (*uuu_notify_fun)(struct uuu_notify, void *data);

int uuu_register_notify_callback(uuu_notify_fun f, void *data);
int uuu_unregister_notify_callback(uuu_notify_fun f);

typedef int(*uuu_show_cfg)(const char *pro, const char *chip, const char *comp, uint16_t vid, uint16_t pid, uint16_t bcdlow, uint16_t bcdhigh, void *p);
int uuu_for_each_cfg(uuu_show_cfg fn, void *p);

typedef int(*uuu_ls_file)(const char *path, void *p);
int uuu_for_each_ls_file(uuu_ls_file fn, const char *path, void *p);

typedef int(*uuu_ls_usb_devices)(const char *path, const char *chip, const char *pro,  uint16_t vid, uint16_t pid, uint16_t bcd, void *p);
int uuu_for_each_devices(uuu_ls_usb_devices fn, void *p);

int uuu_run_cmd(const char * cmd, int dry);
int uuu_run_cmd_script(const char *script, int dry);

int uuu_auto_detect_file(const char * filename);
int uuu_wait_uuu_finish(int deamon, int dry);
int uuu_add_usbpath_filter(const char *path);

/*Set timeout wait for known devices appeared*/
int uuu_set_wait_timeout(int timeout_in_seconds);
/*Set timeout wait for next devices appeared, e.g. FB -> FBK*/
int uuu_set_wait_next_timeout(int timeout_in_seconds);
/*Set usb device polling period */
void uuu_set_poll_period(int period_in_milliseconds);
/*
 * bit 0:15 for libusb
 * bit 16:31 for uuu
 */
void uuu_set_debug_level(uint32_t mask);

/*
 * 0 disable small memory mode, buffer all data, it is used for multi-board program.
 */
void uuu_set_small_mem(uint32_t val);

#define MAX_USER_LEN 128
typedef int (*uuu_askpasswd)(char* prompt, char user[MAX_USER_LEN], char passwd[MAX_USER_LEN]);
int uuu_set_askpasswd(uuu_askpasswd ask);

#endif
