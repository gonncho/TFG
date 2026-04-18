#include <tee_internal_api.h>
#include <tee_internal_api_extensions.h>

#include <secure_counter_ta.h>

/* Per-session state: the base value stored in Secure World */
struct session_state {
	uint32_t base;
};

TEE_Result TA_CreateEntryPoint(void)
{
	DMSG("secure_counter TA created");
	return TEE_SUCCESS;
}

void TA_DestroyEntryPoint(void)
{
	DMSG("secure_counter TA destroyed");
}

TEE_Result TA_OpenSessionEntryPoint(uint32_t param_types,
				    TEE_Param __maybe_unused params[4],
				    void **sess_ctx)
{
	uint32_t exp_param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_NONE,
						   TEE_PARAM_TYPE_NONE,
						   TEE_PARAM_TYPE_NONE,
						   TEE_PARAM_TYPE_NONE);
	struct session_state *state;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	state = TEE_Malloc(sizeof(*state), TEE_MALLOC_FILL_ZERO);
	if (!state)
		return TEE_ERROR_OUT_OF_MEMORY;

	state->base = 0;
	*sess_ctx = state;

	IMSG("secure_counter: session opened");
	return TEE_SUCCESS;
}

void TA_CloseSessionEntryPoint(void *sess_ctx)
{
	struct session_state *state = (struct session_state *)sess_ctx;

	TEE_Free(state);
	IMSG("secure_counter: session closed");
}

static TEE_Result cmd_set_base(struct session_state *state,
			       uint32_t param_types, TEE_Param params[4])
{
	uint32_t exp_param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_INPUT,
						   TEE_PARAM_TYPE_NONE,
						   TEE_PARAM_TYPE_NONE,
						   TEE_PARAM_TYPE_NONE);
	TEE_Time t0, t1;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	TEE_GetSystemTime(&t0);

	state->base = params[0].value.a;

	TEE_GetSystemTime(&t1);

	IMSG("SET_BASE: stored base=%u  (TA elapsed: %u ms + %u us)",
	     state->base,
	     t1.seconds - t0.seconds,
	     (t1.millis >= t0.millis) ? (t1.millis - t0.millis) :
				       (1000 + t1.millis - t0.millis));

	return TEE_SUCCESS;
}

static TEE_Result cmd_get_doubled(struct session_state *state,
				  uint32_t param_types, TEE_Param params[4])
{
	uint32_t exp_param_types = TEE_PARAM_TYPES(TEE_PARAM_TYPE_VALUE_OUTPUT,
						   TEE_PARAM_TYPE_NONE,
						   TEE_PARAM_TYPE_NONE,
						   TEE_PARAM_TYPE_NONE);
	TEE_Time t0, t1;

	if (param_types != exp_param_types)
		return TEE_ERROR_BAD_PARAMETERS;

	TEE_GetSystemTime(&t0);

	params[0].value.a = state->base * 2;

	TEE_GetSystemTime(&t1);

	IMSG("GET_DOUBLED: base=%u  result=%u  (TA elapsed: %u ms + %u us)",
	     state->base,
	     params[0].value.a,
	     t1.seconds - t0.seconds,
	     (t1.millis >= t0.millis) ? (t1.millis - t0.millis) :
				       (1000 + t1.millis - t0.millis));

	return TEE_SUCCESS;
}

TEE_Result TA_InvokeCommandEntryPoint(void *sess_ctx, uint32_t cmd_id,
				      uint32_t param_types, TEE_Param params[4])
{
	struct session_state *state = (struct session_state *)sess_ctx;

	switch (cmd_id) {
	case TA_SECURE_COUNTER_CMD_SET_BASE:
		return cmd_set_base(state, param_types, params);
	case TA_SECURE_COUNTER_CMD_GET_DOUBLED:
		return cmd_get_doubled(state, param_types, params);
	default:
		return TEE_ERROR_BAD_PARAMETERS;
	}
}
