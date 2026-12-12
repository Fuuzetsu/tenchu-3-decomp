#pragma once

// The Xbox compiler can place scalars above its stack cookie. Win32 cl
// 13.10.3077 always puts the automatic cookie at the top of these frames.
// Use x86 for the compiler-generated save and checked return. EAX holds
// the return value through the final fastcall. The check stays in the CRT.
extern "C" unsigned __security_cookie;
extern "C" void __fastcall __security_check_cookie(unsigned value);

#define STACK_COOKIE                         \
    unsigned stackCookie;                    \
    __asm mov eax, __security_cookie         \
    __asm mov stackCookie, eax
#define RETURN_CHECKED(value)                \
    __asm mov eax, value                     \
    __asm mov ecx, stackCookie               \
    __asm call __security_check_cookie
