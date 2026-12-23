#define UT_CUSTOM_MOCK_strlen
#define UT_CUSTOM_MOCK_strchr
#define UT_CUSTOM_MOCK_strcmp
#define UT_CUSTOM_MOCK_strcpy
#define UT_CUSTOM_MOCK_strspn

size_t utm_strlen(const char *s)
{
   size_t n = 0;
   while(s[n]) ++n;
   return n;
}
char *utm_strchr(const char *s, int c)
{
   while(*s && *s != c) ++s;
   return *s == c ? (char *)s : NULL;
}
int utm_strcmp(const char *a, const char *b)
{
   while(*a && *a == *b) { ++a; ++b; }
   return (BYTE)*a - (BYTE)*b;
}
char *utm_strcpy(char *d, const char *s)
{
   char *start = d;
   while((*d++ = *s++) != 0) {}
   return start;
}
size_t utm_strspn(const char *s, const char *set)
{
   size_t n = 0;
   while(s[n] && utm_strchr(set, s[n])) ++n;
   return n;
}
