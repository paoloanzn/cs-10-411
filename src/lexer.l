%option noyywrap nodefault noinput nounput 8bit

%{
// yylex() returns a token kind; yytext[0..yyleng) holds its spelling.
// Brackets use their ASCII codes, and zero denotes EOF.
#define UIR_TOKENS(X) \
X(DEF) X(REF) X(INT) X(BOOL) X(OP) X(ATTR) X(INVALID)

enum UirToken {
    UIR_TOKEN_BASE_ = 255,
#define X(name) name,
    UIR_TOKENS(X)
#undef X
};

const char* uir_token_name(int token) {
    switch (token) {
    case 0: return "EOF";
    case '[': return "'['";
    case ']': return "']'";
#define X(name) case name: return #name;
        UIR_TOKENS(X)
#undef X
    default: return "UNKNOWN";
    }
}
%}

space     [ \t\r\n\f\v]
comment   #[^\r\n]*
gap       ({space}|{comment}[\r\n])*
name      %[A-Za-z0-9_]+
integer   (-?[0-9]+|0x[0-9a-fA-F]+)
opcode    (param|call|stack|index|cast|add|mul|max|div|mod|xor|shl|cmplt|where|assert)
attribute [A-Za-z_][A-Za-z0-9_]*=[A-Za-z0-9_]+

%%

{space}+          { /* Skip ASCII whitespace. */ }
{comment}         { /* Skip to end of line. */ }
{name}{gap}"="    { return DEF; }
{name}            { return REF; }
{integer}         { return INT; }
true|false        { return BOOL; }
{opcode}          { return OP; }
{attribute}       { return ATTR; }
"["|"]"           { return yytext[0]; }
-?[A-Za-z0-9_]+   { return INVALID; } /* Don't split unknown words or malformed integers. */
.                 { return INVALID; }
<<EOF>>           { return 0; }

%%
