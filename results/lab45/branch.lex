TOKEN TABLE (D:\a\SP2_Antonyshyn\SP2_Antonyshyn\results\lab45\branch.a01)
   N  Line  Col  Lexeme       Code  Class       Value
   1     2    1  program         0  Program     
   2     2    9  Br             29  Identifier  id#0
   3     2   11  ;              27  Semicolon   
   4     3    1  var             1  Var         
   5     3    5  int             4  Int         
   6     3    9  A              29  Identifier  id#1
   7     3   10  ,              28  Comma       
   8     3   12  B              29  Identifier  id#2
   9     3   13  ,              28  Comma       
  10     3   15  C              29  Identifier  id#3
  11     3   16  ,              28  Comma       
  12     3   18  M              29  Identifier  id#4
  13     3   19  ;              27  Semicolon   
  14     4    1  begin           2  Begin       
  15     5    5  input           5  Input       
  16     5   11  A              29  Identifier  id#1
  17     5   12  ;              27  Semicolon   
  18     6    5  input           5  Input       
  19     6   11  B              29  Identifier  id#2
  20     6   12  ;              27  Semicolon   
  21     7    5  input           5  Input       
  22     7   11  C              29  Identifier  id#3
  23     7   12  ;              27  Semicolon   
  24     9    5  if              7  If          
  25     9    8  (              25  LParen      
  26     9    9  A              29  Identifier  id#1
  27     9   11  gt             15  Gt          
  28     9   14  B              29  Identifier  id#2
  29     9   15  )              26  RParen      
  30     9   17  then            8  Then        
  31    10    9  if              7  If          
  32    10   12  (              25  LParen      
  33    10   13  A              29  Identifier  id#1
  34    10   15  gt             15  Gt          
  35    10   18  C              29  Identifier  id#3
  36    10   19  )              26  RParen      
  37    10   21  then            8  Then        
  38    10   26  M              29  Identifier  id#4
  39    10   28  >>             16  Assign      
  40    10   31  A              29  Identifier  id#1
  41    10   33  else            9  Else        
  42    10   38  M              29  Identifier  id#4
  43    10   40  >>             16  Assign      
  44    10   43  C              29  Identifier  id#3
  45    11    5  else            9  Else        
  46    12    9  if              7  If          
  47    12   12  (              25  LParen      
  48    12   13  B              29  Identifier  id#2
  49    12   15  gt             15  Gt          
  50    12   18  C              29  Identifier  id#3
  51    12   19  )              26  RParen      
  52    12   21  then            8  Then        
  53    12   26  M              29  Identifier  id#4
  54    12   28  >>             16  Assign      
  55    12   31  B              29  Identifier  id#2
  56    12   33  else            9  Else        
  57    12   38  M              29  Identifier  id#4
  58    12   40  >>             16  Assign      
  59    12   43  C              29  Identifier  id#3
  60    12   44  ;              27  Semicolon   
  61    13    5  output          6  Output      
  62    13   12  M              29  Identifier  id#4
  63    13   13  ;              27  Semicolon   
  64    15    5  if              7  If          
  65    15    8  (              25  LParen      
  66    15    9  (              25  LParen      
  67    15   10  A              29  Identifier  id#1
  68    15   12  eg             12  Eg          
  69    15   15  B              29  Identifier  id#2
  70    15   16  )              26  RParen      
  71    15   18  &&             23  And         
  72    15   21  (              25  LParen      
  73    15   22  A              29  Identifier  id#1
  74    15   24  eg             12  Eg          
  75    15   27  C              29  Identifier  id#3
  76    15   28  )              26  RParen      
  77    15   30  &&             23  And         
  78    15   33  (              25  LParen      
  79    15   34  B              29  Identifier  id#2
  80    15   36  eg             12  Eg          
  81    15   39  C              29  Identifier  id#3
  82    15   40  )              26  RParen      
  83    15   41  )              26  RParen      
  84    15   43  then            8  Then        
  85    15   48  output          6  Output      
  86    15   55  1              30  Number      1
  87    15   57  else            9  Else        
  88    15   62  output          6  Output      
  89    15   69  0              30  Number      0
  90    15   70  ;              27  Semicolon   
  91    16    5  if              7  If          
  92    16    8  (              25  LParen      
  93    16    9  (              25  LParen      
  94    16   10  A              29  Identifier  id#1
  95    16   12  lt             14  Lt          
  96    16   15  0              30  Number      0
  97    16   16  )              26  RParen      
  98    16   18  ||             24  Or          
  99    16   21  (              25  LParen      
 100    16   22  B              29  Identifier  id#2
 101    16   24  lt             14  Lt          
 102    16   27  0              30  Number      0
 103    16   28  )              26  RParen      
 104    16   30  ||             24  Or          
 105    16   33  (              25  LParen      
 106    16   34  C              29  Identifier  id#3
 107    16   36  lt             14  Lt          
 108    16   39  0              30  Number      0
 109    16   40  )              26  RParen      
 110    16   41  )              26  RParen      
 111    16   43  then            8  Then        
 112    16   48  output          6  Output      
 113    16   55  0              30  Number      0
 114    16   57  -              18  Minus       
 115    16   59  1              30  Number      1
 116    16   61  else            9  Else        
 117    16   66  output          6  Output      
 118    16   73  0              30  Number      0
 119    16   74  ;              27  Semicolon   
 120    17    5  if              7  If          
 121    17    8  (              25  LParen      
 122    17    9  !!             22  Not         
 123    17   11  (              25  LParen      
 124    17   12  A              29  Identifier  id#1
 125    17   14  lt             14  Lt          
 126    17   17  (              25  LParen      
 127    17   18  B              29  Identifier  id#2
 128    17   20  +              17  Plus        
 129    17   22  C              29  Identifier  id#3
 130    17   23  )              26  RParen      
 131    17   24  )              26  RParen      
 132    17   25  )              26  RParen      
 133    17   27  then            8  Then        
 134    17   32  output          6  Output      
 135    17   39  10             30  Number      10
 136    17   42  else            9  Else        
 137    17   47  output          6  Output      
 138    17   54  0              30  Number      0
 139    17   55  ;              27  Semicolon   
 140    18    1  end             3  End         
 141    19    1  <EOF>          32  EndOfFile   

IDENTIFIER TABLE
   0  Br
   1  A
   2  B
   3  C
   4  M

CONSTANT TABLE
   0  1
   1  0
   2  10
