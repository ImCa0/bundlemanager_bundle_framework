/*
 * Copyright (c) 2022 Huawei Device Co., Ltd. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without modification,
 * are permitted provided that the following conditions are met:
 *
 * 1. Redistributions of source code must retain the above copyright notice, this list of
 *    conditions and the following disclaimer.
 *
 * 2. Redistributions in binary form must reproduce the above copyright notice, this list
 *    of conditions and the following disclaimer in the documentation and/or other materials
 *    provided with the distribution.
 *
 * 3. Neither the name of the copyright holder nor the names of its contributors may be used
 *    to endorse or promote products derived from this software without specific prior written
 *    permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO,
 * THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR
 * PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR
 * CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL,
 * EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO,
 * PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS;
 * OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY,
 * WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR
 * OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF
 * ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
 */

#include "syscap_tool.h"
#include "hilog/log.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <string.h>
#include <limits.h>
#include <libgen.h>
#include <arpa/inet.h>
#include <securec.h>

typedef struct RequiredProductCompatibilityIDHead {
    uint16_t apiVersion : 15;
    uint16_t apiVersionType : 1;
} RPCIDHead;

static void FreeContextBuffer(char *contextBuffer)
{
    (void)free(contextBuffer);
}

static uint32_t GetFileContext(char *inputFile, char **contextBufPtr, uint32_t *bufferLen)
{
    uint32_t ret;
    FILE *fp = NULL;
    struct stat statBuf;
    char *contextBuffer = NULL;

    ret = stat(inputFile, &statBuf);
    if (ret != 0) {
        HILOG_ERROR(LOG_CORE, "get file(%s) st_mode failed, errno = %d\n", inputFile, errno);
        return -1;
    }
    if (!(statBuf.st_mode & S_IRUSR)) {
        HILOG_ERROR(LOG_CORE, "don't have permission to read the file(%s)\n", inputFile);
        return -1;
    }
    contextBuffer = (char *)malloc(statBuf.st_size + 1);
    if (contextBuffer == NULL) {
        HILOG_ERROR(LOG_CORE, "malloc contextBuffer failed, size = %d, errno = %d\n", (int32_t)statBuf.st_size + 1, errno);
        return -1;
    }
    fp = fopen(inputFile, "r");
    if (fp == NULL) {
        HILOG_ERROR(LOG_CORE, "open file(%s) failed, errno = %d\n", inputFile, errno);
        FreeContextBuffer(contextBuffer);
        return -1;
    }
    ret = fread(contextBuffer, statBuf.st_size, 1, fp);
    if (ret != 1) {
        HILOG_ERROR(LOG_CORE, "read file(%s) failed, errno = %d\n", inputFile, errno);
        FreeContextBuffer(contextBuffer);
        fclose(fp);
        return -1;
    }
    contextBuffer[statBuf.st_size] = '\0';
    fclose(fp);

    *contextBufPtr = contextBuffer;
    *bufferLen = statBuf.st_size + 1;
    return 0;
}

int32_t RPCIDFileDecodeToBuffer(char *inputFile, char **syscapSetBuf, uint32_t *syscapSetLength)
{
    uint32_t ret;
    char *contextBuffer = NULL;
    uint32_t bufferLen;

    ret = GetFileContext(inputFile, &contextBuffer, &bufferLen);
    if (ret != 0) {
        HILOG_ERROR(LOG_CORE, "GetFileContext failed, input file : %s\n", inputFile);
        return -1;
    }

    ret = RPCIDStreamDecodeToBuffer(contextBuffer, bufferLen, syscapSetBuf, syscapSetLength);

    FreeContextBuffer(contextBuffer);

    return ret;
}

int32_t RPCIDStreamDecodeToBuffer(char *contextBuffer, uint32_t bufferLen, char **syscapSetBuf, uint32_t *syscapSetLength)
{
    uint32_t ret;
    char *contextBufferTail = NULL;
    char *syscapBuf = NULL;
    uint32_t syscapBufLen;
    uint16_t sysCaptype, sysCapLength;
    RPCIDHead *headPtr = NULL;
    char *sysCapArrayPtr = NULL;
    *syscapSetBuf = NULL;
    *syscapSetLength = 0;

    contextBufferTail = contextBuffer + bufferLen;
    // 2, to save osSysCaptype & osSysCapLength
    sysCapArrayPtr = contextBuffer + sizeof(RPCIDHead) + 2 * sizeof(uint16_t);
    if (contextBufferTail <= sysCapArrayPtr) {
        HILOG_ERROR(LOG_CORE, "prase failed, format is invaild, in line %d\n", __LINE__);
        return -1;
    }
    headPtr = (RPCIDHead *)contextBuffer;
    if (headPtr->apiVersionType != 1) {
        HILOG_ERROR(LOG_CORE, "prase failed, format is invaild, in line %d\n", __LINE__);
        return -1;
    }

    sysCaptype = ntohs(*(uint16_t *)(sysCapArrayPtr - 2 * sizeof(uint16_t))); // 2, for type & length
    if (sysCaptype != 2) { // 2, app syscap type
        HILOG_ERROR(LOG_CORE, "prase failed, format is invaild, in line %d\n", __LINE__);
        return -1;
    }

    sysCapLength = ntohs(*(uint16_t *)(sysCapArrayPtr - sizeof(uint16_t)));
    if (contextBufferTail < sysCapArrayPtr + sysCapLength) {
        HILOG_ERROR(LOG_CORE, "prase failed, format is invaild, in line %d\n", __LINE__);
        return -1;
    }

    if (sysCapLength == 0) {
        return -1;
    }

    syscapBufLen = sysCapLength / SINGLE_FEAT_LENGTH * SINGLE_SYSCAP_LENGTH;
    syscapBuf = (char *)malloc(syscapBufLen);
    if (syscapBuf == NULL) {
        HILOG_ERROR(LOG_CORE, "malloc syscapBuf failed, size = %u, errno = %d\n", syscapBufLen, errno);
        return -1;
    }

    char *bufferPtr = syscapBuf;
    for (int32_t i = 0; i < (sysCapLength / SINGLE_FEAT_LENGTH); i++) {
        if (*(sysCapArrayPtr + (i + 1) * SINGLE_FEAT_LENGTH - 1) != '\0') {
            HILOG_ERROR(LOG_CORE, "prase failed, format is invaild, in line %d\n", __LINE__);
            (void)free(syscapBuf);
            return -1;
        }
        ret = memcpy_s(bufferPtr, SINGLE_SYSCAP_LENGTH, "SystemCapability.", 18); // 18, sizeof "SystemCapability.\0"
        if (ret != 0) {
            HILOG_ERROR(LOG_CORE, "context of \"os\" array is invaild\n");
            (void)free(syscapBuf);
            return -1;
        }

        ret = strncat_s(bufferPtr, SINGLE_SYSCAP_LENGTH, sysCapArrayPtr + i * SINGLE_FEAT_LENGTH, SINGLE_FEAT_LENGTH);
        if (ret != 0) {
            HILOG_ERROR(LOG_CORE, "strncat_s failed, (%s, %d, %s, %d)\n",
                      syscapBuf, (int32_t)sizeof(syscapBuf), sysCapArrayPtr + i * SINGLE_FEAT_LENGTH, SINGLE_FEAT_LENGTH);
            (void)free(syscapBuf);
            return -1;
        }

        bufferPtr += SINGLE_SYSCAP_LENGTH;
    }

    *syscapSetBuf = syscapBuf;
    *syscapSetLength = syscapBufLen;
    return 0;
}

void FreeDecodeBuffer(char *syscapSetBuf)
{
    (void)free(syscapSetBuf);
}