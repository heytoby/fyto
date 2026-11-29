#ifndef FYTO_COLD_TRACE_H
#define FYTO_COLD_TRACE_H
#include <stdio.h>
#include <stdlib.h>
/* Explicit opt-in diagnostic; no file or QPC calls when unset. */
static void fyto_cold_trace(const char *stage,const wchar_t *name,int wide,int high,int detail)
{
    const char *path=getenv("FYTO_AUDIT_COLD");
    LARGE_INTEGER t,f;FILE *file;
    if(!path || !*path)return;
    QueryPerformanceCounter(&t);QueryPerformanceFrequency(&f);
    file=fopen(path,"ab");
    if(file){fprintf(file,"%lld\t%lld\t%lu\t%s\t%d\t%d\t%d\t%ls\n",
        t.QuadPart,f.QuadPart,GetCurrentThreadId(),stage,wide,high,detail,name?name:L"");fclose(file);}
}
#endif
