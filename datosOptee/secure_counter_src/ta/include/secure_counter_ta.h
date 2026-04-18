#ifndef SECURE_COUNTER_TA_H
#define SECURE_COUNTER_TA_H

/*
 * UUID generated for this TA.
 * Use uuidgen or any RFC 4122 generator.
 */
#define TA_SECURE_COUNTER_UUID \
	{ 0xa6f79cf0, 0x4b3e, 0x11ef, \
		{ 0x89, 0x01, 0x00, 0x02, 0xa5, 0xd5, 0xc5, 0x1b } }

/*
 * CMD_SET_BASE - stores a secret base value in the session state (Secure World).
 *   params[0].value.a  [in]  base value to store
 */
#define TA_SECURE_COUNTER_CMD_SET_BASE    0

/*
 * CMD_GET_DOUBLED - returns base * 2, using the value stored by CMD_SET_BASE.
 *   params[0].value.a  [out] result (base * 2)
 */
#define TA_SECURE_COUNTER_CMD_GET_DOUBLED 1

#endif /* SECURE_COUNTER_TA_H */
