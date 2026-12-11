#pragma once
#ifdef __cplusplus
extern "C" {
#endif
/* Dictation (docs/gamepad-desktop-plan.md, phase 7): dictationd listens to
 * the microphone and gives back what was said, as text. It is not in the
 * system image: PeOS downloads it with its model (question 15), into
 * DICTATION_DIR, and Starlight starts it when someone first dictates
 * (capabilities: microphone, service, fs.read). It owns the name
 * "dictation"; a client needs the "microphone" capability to connect (what
 * it gets back is what the microphone heard).
 *
 * One dictation is one connection: the client sends a dictation_req_t
 * (DICTATION_OP_LISTEN), then gets dictation_ev_t as it goes:
 * LISTENING (the microphone is open), SPEECH (someone speaks), WORKING (the
 * speech is being turned into text), then TEXT, NOTHING (nobody spoke) or
 * ERROR, and the service closes its end. DICTATION_OP_STOP on the same
 * connection ends the listening now (the key let go): what was said until
 * then is turned into text. Closing the connection cancels it.
 *
 * One dictation at a time: a second one gets ERROR (DICTATION_ERR_BUSY).
 * The model is loaded at the first dictation and freed after a minute
 * without one; with no client nothing runs. */

#include <stdint.h>

#define DICTATION_SERVICE_NAME "dictation"
#define DICTATION_DIR "/system/dictation"
#define DICTATION_SERVICE_PATH DICTATION_DIR "/dictationd"
#define DICTATION_MAGIC 0x31544344u   /* "DCT1" */
#define DICTATION_TEXT_MAX 1024u      /* bytes of text, UTF-8, the NUL included */
#define DICTATION_LANG_MAX 8u

/* The download (dictget, phase 7 step 4; questions 11, 14, 15): the files
 * are on peoverse.com in /files/whisper/ (DICTATION_URL; a test image gives
 * another in DICTATION_CFG, "url=..."). There:
 *   dictation.txt       what there is, a line each:
 *                         PEOS-DICTATION 1
 *                         service <file> <bytes> <sha256>
 *                         model <name> <file> <bytes> <sha256>   (small, base, base.en)
 *   dictation.txt.sig   ECDSA P-256 over its SHA-256, as the store's catalog
 *                       (the store's key: /system/config/store.pub)
 *   the files, LICENSE  whisper.cpp's and the models' (MIT)
 * The model: small (base.en for English); settings.cfg dictation_model=base
 * picks the lighter one (base, base.en), =off none (the files go away).
 * DICTATION_DIR then has dictationd, model.bin and DICTATION_HAVE (what is
 * there: "service <sha256>", "model <name> <sha256>"). Nothing in the live
 * session (its files in RAM), unless DICTATION_CFG says live=1 (tests). Settings asks for a
 * new look at once by connecting to DICTGET_SERVICE_NAME (nothing to send). */
#define DICTATION_URL "https://peoverse.com/files/whisper/"
#define DICTATION_CFG "/system/config/dictation.cfg"
#define DICTATION_MANIFEST "dictation.txt"
#define DICTATION_HAVE DICTATION_DIR "/have.txt"
#define DICTGET_SERVICE_NAME "dictget"

enum {
    DICTATION_OP_LISTEN = 1,   /* lang: "it", "en"... ("" : the model's guess) */
    DICTATION_OP_STOP = 2,     /* the listening ends now; its speech is heard */
};

enum {
    DICTATION_EV_LISTENING = 1,
    DICTATION_EV_SPEECH = 2,
    DICTATION_EV_WORKING = 3,
    DICTATION_EV_TEXT = 4,     /* text: what was said */
    DICTATION_EV_NOTHING = 5,  /* nobody spoke (8 s), or only noise */
    DICTATION_EV_ERROR = 6,    /* error: DICTATION_ERR_* */
};

enum {
    DICTATION_ERR_BUSY = 1,    /* another dictation is going on */
    DICTATION_ERR_MIC = 2,     /* no microphone */
    DICTATION_ERR_MODEL = 3,   /* no model, or it does not load */
    DICTATION_ERR_CPU = 4,     /* the processor lacks AVX2 / FMA */
    DICTATION_ERR_REQ = 5,     /* a bad request */
};

typedef struct {
    uint32_t magic;            /* DICTATION_MAGIC */
    uint32_t op;               /* DICTATION_OP_* */
    char lang[DICTATION_LANG_MAX];
} dictation_req_t;

typedef struct {
    uint32_t magic;            /* DICTATION_MAGIC */
    uint32_t kind;             /* DICTATION_EV_* */
    int32_t error;             /* DICTATION_ERR_* (ERROR) */
    uint32_t speech_ms;        /* how long the speech was (WORKING, TEXT) */
    uint32_t work_ms;          /* how long the text took (TEXT) */
    uint32_t _reserved;
    char text[DICTATION_TEXT_MAX];
} dictation_ev_t;

#ifdef __cplusplus
}
#endif
