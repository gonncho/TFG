#include <err.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#include <tee_client_api.h>
#include <secure_counter_ta.h>

/* Returns elapsed nanoseconds between two timespec values */
static long elapsed_ns(struct timespec *t0, struct timespec *t1)
{
	return (t1->tv_sec - t0->tv_sec) * 1000000000L +
	       (t1->tv_nsec - t0->tv_nsec);
}

int main(void)
{
	TEEC_Result res;
	TEEC_Context ctx;
	TEEC_Session sess;
	TEEC_Operation op;
	TEEC_UUID uuid = TA_SECURE_COUNTER_UUID;
	uint32_t err_origin;
	struct timespec t0, t1;

	/* --- Init context --- */
	res = TEEC_InitializeContext(NULL, &ctx);
	if (res != TEEC_SUCCESS)
		errx(1, "TEEC_InitializeContext failed: 0x%x", res);

	/* --- Open session --- */
	res = TEEC_OpenSession(&ctx, &sess, &uuid,
			       TEEC_LOGIN_PUBLIC, NULL, NULL, &err_origin);
	if (res != TEEC_SUCCESS)
		errx(1, "TEEC_OpenSession failed: 0x%x origin 0x%x",
		     res, err_origin);

	/* --- CMD_SET_BASE: store base = 21 in SW --- */
	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_NONE,
					 TEEC_NONE, TEEC_NONE);
	op.params[0].value.a = 21;

	printf("[CA] Sending SET_BASE(21) to Secure World...\n");
	clock_gettime(CLOCK_MONOTONIC, &t0);
	res = TEEC_InvokeCommand(&sess, TA_SECURE_COUNTER_CMD_SET_BASE,
				 &op, &err_origin);
	clock_gettime(CLOCK_MONOTONIC, &t1);
	if (res != TEEC_SUCCESS)
		errx(1, "TEEC_InvokeCommand SET_BASE failed: 0x%x origin 0x%x",
		     res, err_origin);
	printf("[CA] SET_BASE done. CA-side round-trip: %ld us\n",
	       elapsed_ns(&t0, &t1) / 1000);

	/* --- CMD_GET_DOUBLED: retrieve base * 2 --- */
	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_OUTPUT, TEEC_NONE,
					 TEEC_NONE, TEEC_NONE);

	printf("[CA] Invoking GET_DOUBLED...\n");
	clock_gettime(CLOCK_MONOTONIC, &t0);
	res = TEEC_InvokeCommand(&sess, TA_SECURE_COUNTER_CMD_GET_DOUBLED,
				 &op, &err_origin);
	clock_gettime(CLOCK_MONOTONIC, &t1);
	if (res != TEEC_SUCCESS)
		errx(1, "TEEC_InvokeCommand GET_DOUBLED failed: 0x%x origin 0x%x",
		     res, err_origin);
	printf("[CA] GET_DOUBLED result: %u  (expected 42)\n",
	       op.params[0].value.a);
	printf("[CA] GET_DOUBLED round-trip: %ld us\n",
	       elapsed_ns(&t0, &t1) / 1000);

	/* --- Second call: change base and re-compute --- */
	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_INPUT, TEEC_NONE,
					 TEEC_NONE, TEEC_NONE);
	op.params[0].value.a = 100;

	printf("[CA] Sending SET_BASE(100)...\n");
	clock_gettime(CLOCK_MONOTONIC, &t0);
	res = TEEC_InvokeCommand(&sess, TA_SECURE_COUNTER_CMD_SET_BASE,
				 &op, &err_origin);
	clock_gettime(CLOCK_MONOTONIC, &t1);
	if (res != TEEC_SUCCESS)
		errx(1, "TEEC_InvokeCommand SET_BASE failed: 0x%x", res);
	printf("[CA] SET_BASE(100) round-trip: %ld us\n",
	       elapsed_ns(&t0, &t1) / 1000);

	memset(&op, 0, sizeof(op));
	op.paramTypes = TEEC_PARAM_TYPES(TEEC_VALUE_OUTPUT, TEEC_NONE,
					 TEEC_NONE, TEEC_NONE);

	printf("[CA] Invoking GET_DOUBLED...\n");
	clock_gettime(CLOCK_MONOTONIC, &t0);
	res = TEEC_InvokeCommand(&sess, TA_SECURE_COUNTER_CMD_GET_DOUBLED,
				 &op, &err_origin);
	clock_gettime(CLOCK_MONOTONIC, &t1);
	if (res != TEEC_SUCCESS)
		errx(1, "TEEC_InvokeCommand GET_DOUBLED failed: 0x%x", res);
	printf("[CA] GET_DOUBLED result: %u  (expected 200)\n",
	       op.params[0].value.a);
	printf("[CA] GET_DOUBLED round-trip: %ld us\n",
	       elapsed_ns(&t0, &t1) / 1000);

	/* --- Cleanup --- */
	TEEC_CloseSession(&sess);
	TEEC_FinalizeContext(&ctx);

	printf("[CA] Done.\n");
	return 0;
}
