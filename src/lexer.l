%option noyywrap nodefault noinput nounput 8bit

%{
// yylex() returns a token kind; yytext[0..yyleng) holds its spelling.
// Brackets use their ASCII codes, and zero denotes EOF.
enum UirToken {
  DEF = 256, REF, INT, BOOL, OP, ATTR, INVALID
};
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
