#include "qosa_def.h"
#include "qosa_sys.h"
#include "qosa_log.h"
#include "qcm_proj_config.h"
#include "audio_engine.h"

#include <common/bk_include.h>
#include <common/bk_err.h>

#include <string.h>
#if CONFIG_AE_SUPPORT_PROMPT_TONE
#include "audio_engine_prompt_tone.h"
#endif
#include <components/bk_audio/audio_streams/onboard_speaker_stream.h>
#if CONFIG_BK_FACTORY_CONFIG
#include "bk_factory_config.h"
#endif

#if CONFIG_APP_EVT
#include "app_event.h"
#endif


#define QOS_LOG_TAG QOSA_MAKE_LOG_TAG('A', 'E', 'G', 'I')

#if CONFIG_AE_AUDIO_DECODER_G722 && (!CONFIG_ADK_G722_DECODER || !CONFIG_VOICE_SERVICE_G722_DECODER)
#error "CONFIG_AE_AUDIO_DECODER_G722 is enabled, but CONFIG_ADK_G722_DECODER or CONFIG_VOICE_SERVICE_G722_DECODER is not enabled"
#endif

#if CONFIG_AE_AUDIO_ENCODER_G722 && (!CONFIG_ADK_G722_ENCODER || !CONFIG_VOICE_SERVICE_G722_ENCODER)
#error "CONFIG_AE_AUDIO_ENCODER_G722 is enabled, but CONFIG_ADK_G722_ENCODER or CONFIG_VOICE_SERVICE_G722_ENCODER is not enabled"
#endif

#if CONFIG_AE_AUDIO_DECODER_OPUS && (!CONFIG_ADK_OPUS_DECODER || !CONFIG_VOICE_SERVICE_OPUS_DECODER)
#error "CONFIG_AE_AUDIO_DECODER_OPUS is enabled, but CONFIG_ADK_OPUS_DECODER or CONFIG_VOICE_SERVICE_OPUS_DECODER is not enabled"
#endif

#if CONFIG_AE_AUDIO_ENCODER_OPUS && (!CONFIG_ADK_OPUS_ENCODER || !CONFIG_VOICE_SERVICE_OPUS_ENCODER)
#error "CONFIG_AE_AUDIO_ENCODER_OPUS is enabled, but CONFIG_ADK_OPUS_ENCODER or CONFIG_VOICE_SERVICE_OPUS_ENCODER is not enabled"
#endif

#if (CONFIG_AE_AUDIO_ENCODER_G711A || CONFIG_AE_AUDIO_ENCODER_G711U) && (!CONFIG_ADK_G711_ENCODER || !CONFIG_VOICE_SERVICE_G711_ENCODER)
#error "(CONFIG_AE_AUDIO_ENCODER_G711A || CONFIG_AE_AUDIO_ENCODER_G711U) is enabled, but CONFIG_ADK_G711_ENCODER or CONFIG_VOICE_SERVICE_G711_ENCODER is not enabled"
#endif

#if (CONFIG_AE_AUDIO_DECODER_G711A || CONFIG_AE_AUDIO_DECODER_G711U) && (!CONFIG_ADK_G711_DECODER || !CONFIG_VOICE_SERVICE_G711_DECODER)
#error "(CONFIG_AE_AUDIO_DECODER_G711A || CONFIG_AE_AUDIO_DECODER_G711U) is enabled, but CONFIG_ADK_G711_DECODER or CONFIG_VOICE_SERVICE_G711_DECODER is not enabled"
#endif

/* Global handles for audio engine */
struct audio_engine_ctx g_audio_engine = {0};
audio_engine_cfg_t g_audio_engine_cfg = {0};

#if CONFIG_AE_SUPPORT_PROMPT_TONE
audio_engine_prompt_tone_handle_t g_audio_engine_prompt_tone = NULL;
#endif
uint8_t g_volume_level = 7;   // volume level, not gain.
uint8_t g_volume_gain[SPK_VOLUME_LEVEL] = {0};


static uint8_t audio_engine_volume_get_diag_gain(void)
{
    if (g_volume_level > (SPK_VOLUME_LEVEL-1)) {
        g_volume_level = SPK_VOLUME_LEVEL-1;
    }
    return g_volume_gain[g_volume_level];
}
static int audio_engine_volume_init(void)
{
    QLOGI("audio_engine_volume_init\n");

    /* SPK_GAIN_MAX * [(exp(i/(SPK_VOLUME_LEVEL-1)-1)/(exp(1)-1)] */
    uint32_t step[SPK_VOLUME_LEVEL] = {0,6,12,20,28,37,47,58,71,84,100};
    for (uint32_t i = 0; i < SPK_VOLUME_LEVEL; i++) {
        g_volume_gain[i] = SPK_GAIN_MAX * step[i]/100;
    }

    return AUDIO_ENGINE_SUCCESS;
}
static int audio_engine_adjust_voice_gain(uint8_t dig_gain)
{
    voice_handle_t voice_handle = (voice_handle_t)g_audio_engine.voice_handle;
    audio_element_handle_t spk_str = NULL;
    spk_type_t spk_type = SPK_TYPE_INVALID;

    if (!voice_handle) {
        QLOGE("audio engine adjust voice gain failed, voice_handle is NULL\n");
        return AUDIO_ENGINE_ERR_INVALID_PARAM;
    }

    bk_voice_get_spkstr(voice_handle, &spk_str);
    bk_voice_get_spkstr_type(voice_handle, &spk_type);

    if (spk_str && spk_type == SPK_TYPE_ONBOARD)
    {
        onboard_speaker_stream_set_digital_gain(spk_str, dig_gain);
    }
    else
    {
        QLOGE("audio engine adjust voice gain failed, spk_str is not onboard speaker stream\n");
        return AUDIO_ENGINE_ERR_INVALID_PARAM;
    }

    return AUDIO_ENGINE_SUCCESS;
}

void audio_engine_volume_increase(void)
{
    QLOGI(" volume up\r\n");

    if (g_volume_level == (SPK_VOLUME_LEVEL-1))
    {
        QLOGI("volume have reached maximum volume: %d\n", SPK_GAIN_MAX);
        return;
    }

    if (BK_OK == audio_engine_adjust_voice_gain(g_volume_gain[g_volume_level+1]))
    {
        g_volume_level += 1;
        QLOGI("current volume: %d\n", g_volume_level);
    }
    else
    {
        QLOGI("set volume fail\n");
    }
}

void audio_engine_volume_decrease(void)
{
    QLOGI(" volume down\r\n");

    if (g_volume_level == 0)
    {
        QLOGI("volume have reached minimum volume: 0\n");
        return;
    }

    if (BK_OK == audio_engine_adjust_voice_gain(g_volume_gain[g_volume_level-1]))
    {
        g_volume_level -= 1;
        QLOGI("current volume: %d\n", g_volume_level);
    }
    else
    {
        QLOGI("set volume fail\n");
    }
}

#if (CONFIG_ASR_SERVICE)
#include "bk_wanson_asr_intf.h"
void bk_audio_engine_asr_result_handle(uint32_t param)
{
    char *result = (char *)param;
    int   asr_result = 0;

    if(g_audio_engine_cfg.asr_cb != QOSA_NULL){
        asr_result = g_audio_engine_cfg.asr_cb(result);
        if ((asr_result == 0) || (asr_result > 2)) {
            QLOGE("Invalid asr_result: %d, valid range is 1-2\n", asr_result);
            return;
        }

        g_audio_engine.asr_result = asr_result;
        QLOGD("ASR result set to: %d\n", g_audio_engine.asr_result);

        audio_element_handle_t spk_element = bk_voice_get_spk_element(g_audio_engine.voice_handle);
        if (spk_element)
        {
            if (g_audio_engine.asr_result == 1) {
                onboard_speaker_stream_set_input_port_data_valid(spk_element, 0, true);
            } else if (g_audio_engine.asr_result == 2) {
                onboard_speaker_stream_set_input_port_data_valid(spk_element, 0, false);
            } else {
                //nothing todo
            }
        }
    } 
}

#endif

/**
 * @brief Initialize and start audio engine
 * 
 * @param cfg Pointer to audio engine configuration structure
 * @return int 
 *         - 0: Success
 *         - < 0: Error codes
 *             - -1: Invalid parameters
 *             - -2: Voice init failed
 *             - -3: Voice read init failed
 *             - -4: Voice write init failed
 *             - -5: Voice start failed
 *             - -6: Voice read start failed
 *             - -7: Voice write start failed
 */
#if CONFIG_AUDIO_PARA
extern app_aud_para_t *get_app_aud_cust_para(app_aud_service_type_t service_type);
extern void set_app_aud_cust_service_handle(void *service_handle, app_aud_service_type_t service_type);

void bk_audio_set_voc_cust_params(voice_cfg_t * voice_cfg, app_aud_service_type_t service_type)
{
	app_aud_para_t * cust_aud_para = NULL;
	{
		cust_aud_para = get_app_aud_cust_para(AUD_SERVICE_AI_VOC);
		if (cust_aud_para == NULL)
		{
			QLOGE("get_app_aud_cust_para fail\n");
		}
        else
		{
			bk_aud_debug_get_audpara(cust_aud_para, AUD_SERVICE_AI_VOC);
		}

#if CONFIG_VOICE_SERVICE_EQ
		if (voice_cfg->eq_en)
		{
			if (cust_aud_para && cust_aud_para->eq_dl_config.app_eq_en)
			{
				if (1)//(spk_sample_rate == cust_aud_para->eq_dl_config.eq_load.samplerate)
				{
					voice_cfg->eq_en = cust_aud_para->eq_dl_config.eq_en;
					voice_cfg->eq_cfg.eq_alg_cfg.eq_cal_para.eq_en       = cust_aud_para->eq_dl_config.eq_en;
					voice_cfg->eq_cfg.eq_alg_cfg.eq_cal_para.filters     = cust_aud_para->eq_dl_config.filters;
					voice_cfg->eq_cfg.eq_alg_cfg.eq_cal_para.globle_gain = cust_aud_para->eq_dl_config.globle_gain;
					qosa_memcpy(&voice_cfg->eq_cfg.eq_alg_cfg.eq_cal_para.eq_para, &cust_aud_para->eq_dl_config.eq_para, sizeof(eq_para_t)*cust_aud_para->eq_dl_config.filters);
					qosa_memcpy(&voice_cfg->eq_cfg.eq_alg_cfg.eq_cal_para.eq_load, &cust_aud_para->eq_dl_config.eq_load, sizeof(app_eq_load_t));
				} else
				{
					voice_cfg->eq_en = 0;
					QLOGE("voice dl eq init fail, spk_sample_rate not match\n");
				}
			}
		}
#endif

		if (voice_cfg->mic_type == MIC_TYPE_ONBOARD)
		{
			if (cust_aud_para && cust_aud_para->sys_config.app_sys_en)
			{
				voice_cfg->mic_cfg.onboard_mic_cfg.adc_cfg.ana_gain = cust_aud_para->sys_config.mic0_analog_gain;
				voice_cfg->mic_cfg.onboard_mic_cfg.adc_cfg.dig_gain = cust_aud_para->sys_config.mic0_digital_gain;
			}
		}
		if (voice_cfg->spk_type == SPK_TYPE_ONBOARD)
		{
			if (cust_aud_para && cust_aud_para->sys_config.app_sys_en)
			{
				voice_cfg->spk_cfg.onboard_spk_cfg.ana_gain = cust_aud_para->sys_config.speaker_chan0_analog_gain;
				voice_cfg->spk_cfg.onboard_spk_cfg.dig_gain = cust_aud_para->sys_config.speaker_chan0_digital_gain;
			}
		}
		if (voice_cfg->aec_en)
		{
			if (cust_aud_para && cust_aud_para->aec_v3_config.app_aec_en)
			{
				voice_cfg->aec_en = cust_aud_para->aec_v3_config.aec_enable;
				voice_cfg->aec_cfg.aec_alg_cfg.aec_cfg.delay_points = cust_aud_para->aec_v3_config.mic_delay;
				voice_cfg->aec_cfg.aec_alg_cfg.aec_cfg.ec_depth     = cust_aud_para->aec_v3_config.ec_depth;
				voice_cfg->aec_cfg.aec_alg_cfg.aec_cfg.ref_scale    = cust_aud_para->aec_v3_config.ref_scale;
				voice_cfg->aec_cfg.aec_alg_cfg.aec_cfg.ns_level     = cust_aud_para->aec_v3_config.ns_level;
				voice_cfg->aec_cfg.aec_alg_cfg.aec_cfg.ns_para      = cust_aud_para->aec_v3_config.ns_para;
			}
		}
	}
}
#endif

int audio_engine_start(audio_engine_cfg_t *cfg)
{
    int ret = 0;
    
    if (!cfg) {
        QLOGE("Invalid configuration pointer\n");
        return AUDIO_ENGINE_ERR_INVALID_PARAM;
    }
    
    /* Check if already started */
    if (g_audio_engine.is_started) {
        QLOGD("Audio engine already started\n");
        return AUDIO_ENGINE_SUCCESS;
    }
    
    qosa_memcpy(&g_audio_engine_cfg, cfg, sizeof(audio_engine_cfg_t));
    
    /* Validate parameters */
    if (cfg->mic_sample_rate != 8000 && cfg->mic_sample_rate != 16000) {
        QLOGE("Invalid mic sample rate: %d\n", cfg->mic_sample_rate);
        return AUDIO_ENGINE_ERR_INVALID_PARAM;
    }
    
    if (cfg->spk_sample_rate != 8000 && cfg->spk_sample_rate != 16000) {
        QLOGE("Invalid spk sample rate: %d\n", cfg->spk_sample_rate);
        return AUDIO_ENGINE_ERR_INVALID_PARAM;
    }

    /* Initialize voice configuration */
    voice_cfg_t *voice_cfg = (voice_cfg_t *)qosa_malloc(sizeof(voice_cfg_t));
    if (!voice_cfg) {
        QLOGE("Failed to allocate memory for voice_cfg\n");
        return AUDIO_ENGINE_ERR_INIT_FAILED;
    }
    qosa_memset(voice_cfg, 0x00, sizeof(voice_cfg_t));

    /* Configure microphone */
    voice_cfg->mic_type = MIC_TYPE_ONBOARD;
    onboard_mic_stream_cfg_t onboard_mic_cfg = ONBOARD_MIC_ADC_STREAM_CFG_DEFAULT();
    onboard_mic_cfg.adc_cfg.dig_gain = 0x30;
    onboard_mic_cfg.adc_cfg.ana_gain = 0x08;
    onboard_mic_cfg.adc_cfg.sample_rate = cfg->mic_sample_rate;
    /* one frame size, 20ms */
    if (cfg->mic_sample_rate == 8000) {
        onboard_mic_cfg.frame_size = 160;
    } else {
        onboard_mic_cfg.frame_size = 320;
    }
    voice_cfg->mic_cfg.onboard_mic_cfg = onboard_mic_cfg;

    /* Configure AEC */
    voice_cfg->aec_en = cfg->aec_enable;
    aec_v3_algorithm_cfg_t aec_cfg;
    if (cfg->aec_enable) {
        aec_cfg = (aec_v3_algorithm_cfg_t)DEFAULT_AEC_V3_ALGORITHM_CONFIG();
        aec_cfg.aec_cfg.mode = AEC_MODE_HARDWARE;

        if (aec_cfg.aec_cfg.mode == AEC_MODE_HARDWARE)
        {
            onboard_mic_cfg.adc_cfg.chl_num = 2;
            voice_cfg->mic_cfg.onboard_mic_cfg = onboard_mic_cfg;
        }
        voice_cfg->aec_cfg.aec_alg_cfg = aec_cfg;
    }
    
    /* Configure encoder */
    voice_cfg->enc_en = true;
    voice_cfg->enc_type = cfg->enc_type;
    if (cfg->enc_type == AUDIO_ENC_TYPE_G711A) {
        g711_encoder_cfg_t g711_enc_cfg = DEFAULT_G711_ENCODER_CONFIG();
        if (cfg->mic_sample_rate == 8000) {
            g711_enc_cfg.buf_sz = 160;
            g711_enc_cfg.out_block_size = 160;
        } else {
            g711_enc_cfg.buf_sz = 320;
            g711_enc_cfg.out_block_size = 320;
        }
        voice_cfg->enc_cfg.g711_enc_cfg = g711_enc_cfg;
        voice_cfg->read_pool_size = (cfg->mic_sample_rate == 8000) ? 160 : 320;
    }
    #if CONFIG_VOICE_SERVICE_G722_ENCODER
    else if (cfg->enc_type == AUDIO_ENC_TYPE_G722) {
        g722_encoder_cfg_t g722_enc_cfg = DEFAULT_G722_ENCODER_CONFIG();
        if (cfg->mic_sample_rate == 8000) {
            g722_enc_cfg.buf_sz = 160;
            g722_enc_cfg.out_block_size = 80;
        } else {
            g722_enc_cfg.buf_sz = 320;
            g722_enc_cfg.out_block_size = 160;
        }
        voice_cfg->enc_cfg.g722_enc_cfg = g722_enc_cfg;
        voice_cfg->read_pool_size = (cfg->mic_sample_rate == 8000) ? 160 : 320;
    }
    #endif
    #if CONFIG_VOICE_SERVICE_OPUS_ENCODER
    else if (cfg->enc_type == AUDIO_ENC_TYPE_OPUS)
    {
        opus_enc_cfg_t opus_enc_cfg = DEFAULT_OPUS_ENC_CONFIG();
        voice_cfg->enc_cfg.opus_enc_cfg = opus_enc_cfg;
    }
    #endif
    else if (cfg->enc_type == AUDIO_ENC_TYPE_PCM) {
        voice_cfg->read_pool_size = (cfg->mic_sample_rate == 8000) ? 320 : 640;
    }
    
    /* Configure decoder */
    voice_cfg->dec_en = true;
    voice_cfg->dec_type = cfg->dec_type;
    if (cfg->dec_type == AUDIO_DEC_TYPE_G711A) {
        g711_decoder_cfg_t g711_dec_cfg = DEFAULT_G711_DECODER_CONFIG();
        if (cfg->spk_sample_rate == 8000) {
            g711_dec_cfg.buf_sz = 160;
            g711_dec_cfg.out_block_size = 320;
        } else {
            g711_dec_cfg.buf_sz = 320;
            g711_dec_cfg.out_block_size = 640;
        }
        voice_cfg->dec_cfg.g711_dec_cfg = g711_dec_cfg;
        voice_cfg->write_pool_size = (cfg->spk_sample_rate == 8000) ? 160 : 320;
    }
    #if CONFIG_VOICE_SERVICE_G722_DECODER
    else if (cfg->dec_type == AUDIO_DEC_TYPE_G722) {
        g722_decoder_cfg_t g722_dec_cfg = DEFAULT_G722_DECODER_CONFIG();
        if (cfg->spk_sample_rate == 8000) {
            g722_dec_cfg.buf_sz = 80;
            g722_dec_cfg.out_block_size = 320;
        } else {
            g722_dec_cfg.buf_sz = 160;
            g722_dec_cfg.out_block_size = 640;
        }
        voice_cfg->dec_cfg.g722_dec_cfg = g722_dec_cfg;
        voice_cfg->write_pool_size = (cfg->spk_sample_rate == 8000) ? 80 : 160;
    }
    #endif
    #if CONFIG_VOICE_SERVICE_OPUS_DECODER
    else if (cfg->dec_type == AUDIO_DEC_TYPE_OPUS)
    {
        opus_dec_cfg_t opus_dec_cfg = DEFAULT_OPUS_DEC_CONFIG();
        voice_cfg->dec_cfg.opus_dec_cfg = opus_dec_cfg;
    }
    #endif
    else if (cfg->dec_type == AUDIO_DEC_TYPE_PCM) {
        voice_cfg->write_pool_size = (cfg->spk_sample_rate == 8000) ? 320 : 640;
    }
    
    /* Configure speaker */
    voice_cfg->spk_type = SPK_TYPE_ONBOARD;
    onboard_speaker_stream_cfg_t onboard_spk_cfg = ONBOARD_SPEAKER_STREAM_CFG_DEFAULT();
    onboard_spk_cfg.sample_rate = cfg->spk_sample_rate;
    onboard_spk_cfg.frame_size = (cfg->spk_sample_rate == 8000) ? 320 : 640;

    onboard_spk_cfg.pa_ctrl_en = cfg->pa_enable;
    onboard_spk_cfg.pa_ctrl_gpio = cfg->pa_gpio;
    onboard_spk_cfg.pa_on_level = cfg->pa_on_level;
    onboard_spk_cfg.pa_on_delay = cfg->pa_on_delay;
    onboard_spk_cfg.pa_off_delay = cfg->pa_off_delay;
    onboard_spk_cfg.dig_gain = cfg->dig_gain;
    onboard_spk_cfg.ana_gain = cfg->ana_gain;
#if CONFIG_AE_SUPPORT_PROMPT_TONE
    onboard_spk_cfg.multi_in_port_num++;
#endif

    voice_cfg->spk_cfg.onboard_spk_cfg = onboard_spk_cfg;
    
    /* Configure EQ */
#if CONFIG_VOICE_SERVICE_EQ
    if (cfg->eq_enable > 0) {
        voice_cfg->eq_en = true;
        eq_algorithm_cfg_t eq_cfg = DEFAULT_EQ_ALGORITHM_CONFIG();
        eq_cfg.eq_chl_num = cfg->eq_enable;
        voice_cfg->eq_cfg.eq_alg_cfg = eq_cfg;
    } else {
        voice_cfg->eq_en = false;
    }
#endif

#if (CONFIG_ASR_SERVICE)
    asr_cfg_t asr_cfg = {0};
    asr_cfg_t t_asr_cfg = ASR_BY_ONBOARD_MIC_CFG_DEFAULT();
    asr_cfg = t_asr_cfg;
    asr_cfg.asr_en = true;
    if (cfg->mic_sample_rate != asr_cfg.asr_sample_rate)
    {
    #if CONFIG_ADK_RSP_ALGORITHM
        asr_cfg.asr_rsp_en = true;
        asr_cfg.rsp_cfg.rsp_alg_cfg.rsp_cfg.src_rate = cfg->mic_sample_rate;
    #else
        asr_cfg.asr_rsp_en = false;
        QLOGE("Need Open the aud resample Macro\n");
        goto cleanup_asr;
    #endif
    } else
    {
        asr_cfg.asr_rsp_en = false;
    }
    if (voice_cfg->aec_en) {
        voice_cfg->aec_cfg.aec_alg_cfg.multi_out_port_num++;
    } else
    {
        voice_cfg->mic_cfg.onboard_mic_cfg.multi_out_port_num++;
    }
#endif

#if CONFIG_AUDIO_PARA
    bk_audio_set_voc_cust_params(voice_cfg, AUD_SERVICE_AI_VOC);
#endif

    /* Configure event callback */
    voice_cfg->event_handle = cfg->event_cb;
    voice_cfg->args = cfg->user_data;

    /* Initialize voice service */
    g_audio_engine.voice_handle = bk_voice_init(voice_cfg);
    if (!g_audio_engine.voice_handle) {
        QLOGE("Voice init failed\n");
        ret = AUDIO_ENGINE_ERR_VOICE_INIT;
        goto cleanup;
    }

#if (CONFIG_ASR_SERVICE)
    if (asr_cfg.asr_en == true)
    {
        asr_cfg.args		 = NULL;
        asr_cfg.event_handle = NULL;
        g_audio_engine.asr_handle = bk_asr_create(&asr_cfg);
        if (!g_audio_engine.asr_handle)
        {
            QLOGE("asr init fail\n");
            goto cleanup_asr;
        }
        g_audio_engine.asr_handle->mic_str = (audio_element_handle_t)bk_voice_get_mic_str(g_audio_engine.voice_handle, voice_cfg);
        if (cfg->mic_sample_rate == 16000) {
            asr_cfg.read_pool_size = cfg->mic_sample_rate * 2 * 20 / 1000;
        }
        else if (cfg->mic_sample_rate == 8000) {
            asr_cfg.read_pool_size = 2 * cfg->mic_sample_rate * 2 * 20 / 1000;
        }

        bk_asr_init(&asr_cfg, g_audio_engine.asr_handle);

        {
            aud_asr_cfg_t aud_asr_cfg = AUDIO_ASR_CFG_DEFAULT();
            aud_asr_cfg.asr_handle	  = g_audio_engine.asr_handle;
            aud_asr_cfg.aud_asr_result_handle = bk_audio_engine_asr_result_handle;
            aud_asr_cfg.aud_asr_init          = bk_wanson_asr_common_init;
            aud_asr_cfg.aud_asr_deinit        = bk_wanson_asr_common_deinit;
            aud_asr_cfg.aud_asr_recog         = bk_wanson_asr_recog;
            g_audio_engine.aud_asr_handle = bk_aud_asr_init(&aud_asr_cfg);
            if (!g_audio_engine.aud_asr_handle)
            {
                QLOGE("aud asr init fail\n");
                goto cleanup_asr;
            }
        }
    }
#endif

#if CONFIG_AUDIO_PARA
    bk_app_aud_get_service_handle((void *)g_audio_engine.voice_handle, AUD_SERVICE_AI_VOC);
    set_app_aud_cust_service_handle((void *)g_audio_engine.voice_handle, AUD_SERVICE_AI_VOC);
#endif

    /* Initialize voice read service */
    voice_read_cfg_t voice_read_cfg = VOICE_READ_CFG_DEFAULT();
    voice_read_cfg.voice_handle = g_audio_engine.voice_handle;
    voice_read_cfg.max_read_size = (cfg->mic_sample_rate * 2 * 20 / 1000)/4; // one frame size(20ms)
    voice_read_cfg.voice_read_callback = cfg->read_cb;
    voice_read_cfg.args = cfg->user_data;
    
    g_audio_engine.read_handle = bk_voice_read_init(&voice_read_cfg);
    if (!g_audio_engine.read_handle) {
        QLOGE("Voice read init failed\n");
        ret = AUDIO_ENGINE_ERR_READ_INIT;
        goto cleanup_voice;
    }

    /* Initialize voice write service */
    voice_write_cfg_t voice_write_cfg = VOICE_WRITE_CFG_DEFAULT();
    voice_write_cfg.voice_handle = g_audio_engine.voice_handle;
    voice_write_cfg.node_size = voice_cfg->write_pool_size;
    voice_write_cfg.node_num = 10;// 10 frames buffer

    #if CONFIG_VOICE_SERVICE_OPUS_DECODER
    if(cfg->enc_type == AUDIO_ENC_TYPE_OPUS)
    {
        voice_write_cfg.write_buf_type = PORT_TYPE_FB;
        voice_write_cfg.node_size = 160;
        voice_write_cfg.node_num = 16;
    }
    #endif
    g_audio_engine.write_handle = bk_voice_write_init(&voice_write_cfg);
    if (!g_audio_engine.write_handle) {
        QLOGE("Voice write init failed\n");
        ret = AUDIO_ENGINE_ERR_WRITE_INIT;
        goto cleanup_read;
    }

    /* Start voice service */
    if (BK_OK != bk_voice_start(g_audio_engine.voice_handle)) {
        QLOGE("Voice start failed\n");
        ret = AUDIO_ENGINE_ERR_VOICE_START;
        goto cleanup_write;
    }

    /* Start voice read service */
    if (BK_OK != bk_voice_read_start(g_audio_engine.read_handle)) {
        QLOGE("Voice read start failed\n");
        ret = AUDIO_ENGINE_ERR_READ_START;
        goto cleanup_voice_start;
    }

    /* Start voice write service */
    if (BK_OK != bk_voice_write_start(g_audio_engine.write_handle)) {
        QLOGE("Voice write start failed\n");
        ret = AUDIO_ENGINE_ERR_WRITE_START;
        goto cleanup_read_start;
    }

#if (CONFIG_ASR_SERVICE)
    if (asr_cfg.asr_en == true)
    {
        if (BK_OK != bk_asr_start(g_audio_engine.asr_handle))
        {
            QLOGE("asr start fail\n");
            goto cleanup_asr;
        }
        if (BK_OK != bk_aud_asr_start(g_audio_engine.aud_asr_handle))
        {
            QLOGE("aud asr start fail\n");
            goto cleanup_asr;
        }
    }
#endif
    if(voice_cfg)
    {
        qosa_free(voice_cfg);
        voice_cfg = NULL;
    }
    g_audio_engine.is_started = true;
    QLOGI("Audio engine started successfully\n");
    return AUDIO_ENGINE_SUCCESS;

cleanup_read_start:
    bk_voice_read_stop(g_audio_engine.read_handle);
cleanup_voice_start:
    bk_voice_stop(g_audio_engine.voice_handle);
cleanup_write:
    bk_voice_write_deinit(g_audio_engine.write_handle);
    g_audio_engine.write_handle = NULL;
cleanup_read:
    bk_voice_read_deinit(g_audio_engine.read_handle);
    g_audio_engine.read_handle = NULL;
cleanup_voice:
    bk_voice_deinit(g_audio_engine.voice_handle);
    g_audio_engine.voice_handle = NULL;
#if (CONFIG_ASR_SERVICE)
cleanup_asr:
    if (g_audio_engine.aud_asr_handle) {
        bk_aud_asr_stop(g_audio_engine.aud_asr_handle);
    }
    if (g_audio_engine.asr_handle) {
        bk_asr_stop(g_audio_engine.asr_handle);
    }
    if (g_audio_engine.aud_asr_handle) {
        bk_aud_asr_deinit(g_audio_engine.aud_asr_handle);
    }
    if (g_audio_engine.asr_handle) {
        bk_asr_deinit(g_audio_engine.asr_handle);
    }
    g_audio_engine.asr_handle = NULL;
    g_audio_engine.aud_asr_handle = NULL;
#endif

cleanup:
    if(voice_cfg)
    {
        qosa_free(voice_cfg);
        voice_cfg = NULL;
    }
    return ret;
}

/**
 * @brief Stop audio engine and cleanup resources
 * 
 * @return int 
 *         - 0: Success
 *         - -1: Audio engine not started
 *         - -2: Stop operations failed
 */
int audio_engine_stop(void)
{
    if (!g_audio_engine.is_started) {
        QLOGD("Audio engine not started\n");
        return AUDIO_ENGINE_ERR_NOT_STARTED;
    }

    int ret = AUDIO_ENGINE_SUCCESS;

#if (CONFIG_ASR_SERVICE)
    if (g_audio_engine.aud_asr_handle) {
        if (BK_OK != bk_aud_asr_stop(g_audio_engine.aud_asr_handle)) {
            QLOGE("aud asr stop failed\n");
            ret = AUDIO_ENGINE_ERR_ASR_STOP;
        }
    }
    if (g_audio_engine.asr_handle) {
        if (BK_OK != bk_asr_stop(g_audio_engine.asr_handle)) {
            QLOGE("asr stop failed\n");
            ret = AUDIO_ENGINE_ERR_ASR_STOP;
        }
    }
    if (g_audio_engine.aud_asr_handle) {
        bk_aud_asr_deinit(g_audio_engine.aud_asr_handle);
    }
    if (g_audio_engine.asr_handle) {
        bk_asr_deinit(g_audio_engine.asr_handle);
    }
    g_audio_engine.asr_result = 0;
    g_audio_engine.asr_handle = NULL;
    g_audio_engine.aud_asr_handle = NULL;
#endif

#if CONFIG_AE_SUPPORT_PROMPT_TONE
    if (BK_OK != audio_engine_prompt_tone_deinit(g_audio_engine_prompt_tone))
    {
        QLOGE("deinit audio engine prompt tone fail\n");
        ret = BK_FAIL;
    }
    g_audio_engine_prompt_tone = NULL;
#endif

    /* Stop voice write service */
    if (g_audio_engine.write_handle) {
        if (BK_OK != bk_voice_write_stop(g_audio_engine.write_handle)) {
            QLOGE("Voice write stop failed\n");
            ret = AUDIO_ENGINE_ERR_WRITE_STOP;
        }
    }
    
    /* Stop voice read service */
    if (g_audio_engine.read_handle) {
        if (BK_OK != bk_voice_read_stop(g_audio_engine.read_handle)) {
            QLOGE("Voice read stop failed\n");
            ret = AUDIO_ENGINE_ERR_READ_STOP;
        }
    }
    
    /* Stop voice service */
    if (g_audio_engine.voice_handle) {
        if (BK_OK != bk_voice_stop(g_audio_engine.voice_handle)) {
            QLOGE("Voice stop failed\n");
            ret = AUDIO_ENGINE_ERR_VOICE_STOP;
        }
    }
    
    /* Deinit voice write service */
    if (g_audio_engine.write_handle) {
        bk_voice_write_deinit(g_audio_engine.write_handle);
        g_audio_engine.write_handle = NULL;
    }
    
    /* Deinit voice read service */
    if (g_audio_engine.read_handle) {
        bk_voice_read_deinit(g_audio_engine.read_handle);
        g_audio_engine.read_handle = NULL;
    }
    
    /* Deinit voice service */
    if (g_audio_engine.voice_handle) {
        bk_voice_deinit(g_audio_engine.voice_handle);
        g_audio_engine.voice_handle = NULL;
    }
    
    g_audio_engine.is_started = false;
    QLOGI("Audio engine stopped successfully\n");
    return ret;
}

/**
 * @brief Check if audio engine is currently running
 * 
 * @return bool 
 *         - true: Audio engine is running
 *         - false: Audio engine is not running
 */
bool audio_engine_is_running(void)
{
    return g_audio_engine.is_started;
}
/**
 * @brief Get audio engine encoder type
 * 
 * @return audio_enc_type_t 
 */
audio_enc_type_t audio_engine_get_encoder_type(void)
{
    if (!g_audio_engine.is_started) {
        return AUDIO_ENC_TYPE_INVALID;
    }
    return g_audio_engine_cfg.enc_type;
}
/**
 * @brief Get audio engine decoder type
 * 
 * @return audio_dec_type_t 
 */
audio_dec_type_t audio_engine_get_decoder_type(void)
{
    if (!g_audio_engine.is_started) {
        return AUDIO_DEC_TYPE_INVALID;
    }
    return g_audio_engine_cfg.dec_type;
}
/**
 * @brief Write audio data to speaker
 * 
 * @param data Pointer to audio data
 * @param size Size of audio data in bytes
 * @param timeout_ms Timeout in milliseconds
 * @return int 
 *         - 0: Success
 *         - < 0: Error codes
 */
/* Voice read callback example */
static int voice_read_callback(unsigned char *data, unsigned int len, void *args)
{
    int ret = 0;

    #if (CONFIG_ASR_SERVICE)
    if (g_audio_engine.asr_result == 1)
    #endif
    {
        ret = bk_voice_write_frame_data(g_audio_engine.write_handle, (char *)data, len);
    }

    if (ret != len)
    {
        //QLOGE("%s, %d, bk_voice_write_frame_data: %d != %d\n", __func__, __LINE__, ret, len);
    }
    else
    {
        //QLOGD("%s, %d, len: %d\n", __func__, __LINE__, len);
    }

    return ret;
}
int audio_engine_write_data(const uint8_t *data, uint32_t size, uint32_t timeout_ms)
{
    if (!g_audio_engine.is_started || !g_audio_engine.write_handle) {
        return AUDIO_ENGINE_ERR_NOT_STARTED;
    }

    #if (CONFIG_ASR_SERVICE)
    if (g_audio_engine.asr_result != 1)
    {
        return AUDIO_ENGINE_ERR_ASR_STOP;
    }
    #endif
    return bk_voice_write_frame_data(g_audio_engine.write_handle, (char *)data, size);
}

/**
 * @brief Get audio engine error string
 * 
 * @param err Error code
 * @return const char* Error description string
 */
const char *audio_engine_err_to_str(int err)
{
    switch (err) {
        case AUDIO_ENGINE_SUCCESS:
            return "Success";
        case AUDIO_ENGINE_ERR_INVALID_PARAM:
            return "Invalid parameters";
        case AUDIO_ENGINE_ERR_NOT_STARTED:
            return "Audio engine not started";
        case AUDIO_ENGINE_ERR_VOICE_INIT:
            return "Voice init failed";
        case AUDIO_ENGINE_ERR_READ_INIT:
            return "Voice read init failed";
        case AUDIO_ENGINE_ERR_WRITE_INIT:
            return "Voice write init failed";
        case AUDIO_ENGINE_ERR_VOICE_START:
            return "Voice start failed";
        case AUDIO_ENGINE_ERR_READ_START:
            return "Voice read start failed";
        case AUDIO_ENGINE_ERR_WRITE_START:
            return "Voice write start failed";
        case AUDIO_ENGINE_ERR_VOICE_STOP:
            return "Voice stop failed";
        case AUDIO_ENGINE_ERR_READ_STOP:
            return "Voice read stop failed";
        case AUDIO_ENGINE_ERR_WRITE_STOP:
            return "Voice write stop failed";
        default:
            return "Unknown error";
    }
}
/* Voice event callback example */
static bk_err_t voice_event_callback(voice_evt_t event, void *data, void *args)
{
    QLOGI("Voice event: %d\n", event);
    return BK_OK;
}

/**
 * @brief Convert string to audio encoder type
 * 
 * @param enc_str Encoder type string ("PCM", "G711A", "G711U", "G722", "OPUS")
 * @return audio_enc_type_t Encoder type enum value
 */
audio_enc_type_t audio_engine_str_to_enc_type(const char *enc_str)
{
    if (!enc_str) {
        QLOGE("Invalid encoder type string pointer\n");
        return AUDIO_ENC_TYPE_INVALID;
    }
    
    if (qosa_strcasecmp(enc_str, "PCM") == 0) {
        return AUDIO_ENC_TYPE_PCM;
    } else if (qosa_strcasecmp(enc_str, "G711A") == 0) {
        return AUDIO_ENC_TYPE_G711A;
    } else if (qosa_strcasecmp(enc_str, "G711U") == 0) {
        return AUDIO_ENC_TYPE_G711U;
    } else if (qosa_strcasecmp(enc_str, "G722") == 0) {
        return AUDIO_ENC_TYPE_G722;
    } else if (qosa_strcasecmp(enc_str, "OPUS") == 0) {
        return AUDIO_ENC_TYPE_OPUS;
    } else {
        QLOGE("Unknown encoder type string: %s\n", enc_str);
        return AUDIO_ENC_TYPE_INVALID;
    }
}

/**
 * @brief Convert string to audio decoder type
 * 
 * @param dec_str Decoder type string ("PCM", "G711A", "G711U", "G722", "OPUS")
 * @return audio_dec_type_t Decoder type enum value
 */
audio_dec_type_t audio_engine_str_to_dec_type(const char *dec_str)
{
    if (!dec_str) {
        QLOGE("Invalid decoder type string pointer\n");
        return AUDIO_DEC_TYPE_INVALID;
    }
    
    if (qosa_strcasecmp(dec_str, "PCM") == 0) {
        return AUDIO_DEC_TYPE_PCM;
    } else if (qosa_strcasecmp(dec_str, "G711A") == 0) {
        return AUDIO_DEC_TYPE_G711A;
    } else if (qosa_strcasecmp(dec_str, "G711U") == 0) {
        return AUDIO_DEC_TYPE_G711U;
    } else if (qosa_strcasecmp(dec_str, "G722") == 0) {
        return AUDIO_DEC_TYPE_G722;
    } else if (qosa_strcasecmp(dec_str, "OPUS") == 0) {
        return AUDIO_DEC_TYPE_OPUS;
    } else {
        QLOGE("Unknown decoder type string: %s\n", dec_str);
        return AUDIO_DEC_TYPE_INVALID;
    }
}

int audio_engine_init(void)
{
    audio_engine_cfg_t cfg = {
        .mic_sample_rate = CONFIG_AE_AUDIO_ADC_SAMP_RATE,
        .spk_sample_rate = CONFIG_AE_AUDIO_DAC_SAMP_RATE,
        .aec_enable = 3,
        .eq_enable = 0,
        .enc_type = AUDIO_ENC_TYPE_INVALID,
        .dec_type = AUDIO_DEC_TYPE_INVALID,
        .event_cb = voice_event_callback,
        .read_cb = voice_read_callback,
        .user_data = NULL,
        .pa_enable = CONFIG_AE_ENABLE_PA_CNTRL,
        .pa_gpio = CONFIG_AE_PA_CNTRL_GPIO,
        .pa_on_level = CONFIG_AE_PA_ON_LEVEL,
        .pa_on_delay = CONFIG_AE_PA_ON_DELAY,
        .pa_off_delay = CONFIG_AE_PA_OFF_DELAY,
        .dig_gain = CONFIG_AE_DEFAULT_DIG_GAIN,
        .ana_gain = CONFIG_AE_DEFAULT_ANA_GAIN,
    };

    if (AUDIO_ENGINE_SUCCESS != audio_engine_volume_init()) {
        QLOGE("Failed to init volume\n");
        return AUDIO_ENGINE_ERR_INIT_FAILED;
    }

    cfg.dig_gain = audio_engine_volume_get_diag_gain();

    cfg.enc_type = audio_engine_str_to_enc_type(CONFIG_AE_AUDIO_ENCODER_TYPE);
    cfg.dec_type = audio_engine_str_to_dec_type(CONFIG_AE_AUDIO_DECODER_TYPE);

    int ret = audio_engine_start(&cfg);
    if (ret != AUDIO_ENGINE_SUCCESS) {
        QLOGE("Failed to start audio engine: %s\n", audio_engine_err_to_str(ret));
        return ret;
    }

#if CONFIG_AE_SUPPORT_PROMPT_TONE
    audio_engine_prompt_tone_cfg_t prompt_tone_cfg = DEFAULT_AUDIO_ENGINE_PROMPT_TONE_CONFIG();
    bk_voice_get_spkstr(g_audio_engine.voice_handle, &prompt_tone_cfg.spk_stream);
    g_audio_engine_prompt_tone = audio_engine_prompt_tone_init(&prompt_tone_cfg);
    if (!g_audio_engine_prompt_tone)
    {
        QLOGE("Failed to init prompt tone\n");
        return AUDIO_ENGINE_ERR_INIT_FAILED;
    }
#endif

    QLOGI("audio engine started successfully\n");

    return AUDIO_ENGINE_SUCCESS;
}

int audio_engine_deinit(void)
{
    return audio_engine_stop();
}
