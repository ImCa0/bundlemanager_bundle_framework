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

#ifndef _SYSCAP_TOOL_H
#define _SYSCAP_TOOL_H

#include "stdint.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif /* __cplusplus */
#endif /* __cplusplus */

#define SINGLE_FEAT_LENGTH  (32 * 8)
#define SINGLE_SYSCAP_LENGTH  (SINGLE_FEAT_LENGTH + 17) // 17, size of prefix "SystemCapability."

/**
 * @brief parse rpcid.sc, get the syscap info.
 * @param inputFile Indicates the path rpcid.sc.
 * @param syscapSetBuf Indicates the arrays of syscap string prased from rpcid.sc,
 * after useing, need to free if through FreeDecodeBuffer().
 * @param syscapSetLength Indicates the length of syscapSetBuf, the length of single syscap is SINGLE_SYSCAP_LENGTH.
 * @return Returns 0 if prase successfully; returns -1  otherwise.
 */
int32_t RPCIDFileDecodeToBuffer(char *inputFile, char **syscapSetBuf, uint32_t *syscapSetLength);

/**
 * @brief parse rpcid stream, get the syscap info.
 * @param contextBuffer Indicates the buffer of rpcid stream.
 * @param bufferLen Indicates the length of rpcid stream buffer.
 * @param syscapSetBuf Indicates the arrays of syscap string prased from rpcid.sc,
 * after useing, need to free if through FreeDecodeBuffer().
 * @param syscapSetLength Indicates the length of syscapSetBuf, the length of single syscap is SINGLE_SYSCAP_LENGTH.
 * @return Returns 0 if prase successfully; returns -1 otherwise.
 */
int32_t RPCIDStreamDecodeToBuffer(char *contextBuffer, uint32_t bufferLen,
                                  char **syscapSetBuf, uint32_t *syscapSetLength);

/**
 * @brief free the buffer alloced in RPCIDFileDecodeToBuffer() or RPCIDStreamDecodeToBuffer().
 * @param syscapBuf Indicates the buffer address.
 */
void FreeDecodeBuffer(char *syscapBuf);

#ifdef __cplusplus
#if __cplusplus
}
#endif /* __cplusplus */
#endif /* __cplusplus */

#endif /* _SYSCAP_TOOL_H */