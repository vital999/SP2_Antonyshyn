TOKEN TABLE (D:\a\SP2_Antonyshyn\SP2_Antonyshyn\results\lab45\syntax\e9_multi.a01)
   N  Line  Col  Lexeme       Code  Class       Value
   1     2    1  program         0  Program     
   2     2    9  Ei             29  Identifier  id#0
   3     2   11  ;              27  Semicolon   
   4     3    1  var             1  Var         
   5     3    5  int             4  Int         
   6     3    9  A              29  Identifier  id#1
   7     3   10  ,              28  Comma       
   8     3   12  B              29  Identifier  id#2
   9     3   14  C              29  Identifier  id#3
  10     3   15  ;              27  Semicolon   
  11     4    1  begin           2  Begin       
  12     5    5  input           5  Input       
  13     5   11  A              29  Identifier  id#1
  14     5   12  ;              27  Semicolon   
  15     6    5  B              29  Identifier  id#2
  16     6    7  >>             16  Assign      
  17     6   10  A              29  Identifier  id#1
  18     6   12  +              17  Plus        
  19     6   13  *              19  Mul         
  20     6   15  2              30  Number      2
  21     6   16  ;              27  Semicolon   
  22     7    5  output          6  Output      
  23     7   12  (              25  LParen      
  24     7   13  A              29  Identifier  id#1
  25     7   14  ;              27  Semicolon   
  26     8    5  repeat         10  Repeat      
  27     9    9  A              29  Identifier  id#1
  28     9   11  >>             16  Assign      
  29     9   14  A              29  Identifier  id#1
  30     9   16  -              18  Minus       
  31     9   18  1              30  Number      1
  32    10    5  until          11  Until       
  33    10   11  (              25  LParen      
  34    10   12  A              29  Identifier  id#1
  35    10   14  lt             14  Lt          
  36    10   17  0              30  Number      0
  37    10   18  )              26  RParen      
  38    10   19  ;              27  Semicolon   
  39    11    5  if              7  If          
  40    11    8  A              29  Identifier  id#1
  41    11   10  gt             15  Gt          
  42    11   13  B              29  Identifier  id#2
  43    11   15  then            8  Then        
  44    11   20  output          6  Output      
  45    11   27  A              29  Identifier  id#1
  46    11   28  ;              27  Semicolon   
  47    12    5  output          6  Output      
  48    12   12  B              29  Identifier  id#2
  49    12   13  ;              27  Semicolon   
  50    13    1  end             3  End         
  51    14    1  <EOF>          32  EndOfFile   

IDENTIFIER TABLE
   0  Ei
   1  A
   2  B
   3  C

CONSTANT TABLE
   0  2
   1  1
   2  0
