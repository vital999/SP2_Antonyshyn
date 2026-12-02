TOKEN TABLE (D:\a\SP2_Antonyshyn\SP2_Antonyshyn\results\lab45\cycle.a01)
   N  Line  Col  Lexeme       Code  Class       Value
   1     2    1  program         0  Program     
   2     2    9  Cy             29  Identifier  id#0
   3     2   11  ;              27  Semicolon   
   4     3    1  var             1  Var         
   5     3    5  int             4  Int         
   6     3    9  A              29  Identifier  id#1
   7     3   10  ,              28  Comma       
   8     3   12  B              29  Identifier  id#2
   9     3   13  ,              28  Comma       
  10     3   15  I              29  Identifier  id#3
  11     3   16  ,              28  Comma       
  12     3   18  J              29  Identifier  id#4
  13     3   19  ,              28  Comma       
  14     3   21  X              29  Identifier  id#5
  15     3   22  ;              27  Semicolon   
  16     4    1  begin           2  Begin       
  17     5    5  input           5  Input       
  18     5   11  A              29  Identifier  id#1
  19     5   12  ;              27  Semicolon   
  20     6    5  input           5  Input       
  21     6   11  B              29  Identifier  id#2
  22     6   12  ;              27  Semicolon   
  23     8    5  I              29  Identifier  id#3
  24     8    7  >>             16  Assign      
  25     8   10  A              29  Identifier  id#1
  26     8   11  ;              27  Semicolon   
  27     9    5  repeat         10  Repeat      
  28    10    9  output          6  Output      
  29    10   16  I              29  Identifier  id#3
  30    10   18  *              19  Mul         
  31    10   20  I              29  Identifier  id#3
  32    10   21  ;              27  Semicolon   
  33    11    9  I              29  Identifier  id#3
  34    11   11  >>             16  Assign      
  35    11   14  I              29  Identifier  id#3
  36    11   16  +              17  Plus        
  37    11   18  1              30  Number      1
  38    11   19  ;              27  Semicolon   
  39    12    5  until          11  Until       
  40    12   11  (              25  LParen      
  41    12   12  I              29  Identifier  id#3
  42    12   14  gt             15  Gt          
  43    12   17  B              29  Identifier  id#2
  44    12   18  )              26  RParen      
  45    12   19  ;              27  Semicolon   
  46    14    5  X              29  Identifier  id#5
  47    14    7  >>             16  Assign      
  48    14   10  0              30  Number      0
  49    14   11  ;              27  Semicolon   
  50    15    5  I              29  Identifier  id#3
  51    15    7  >>             16  Assign      
  52    15   10  1              30  Number      1
  53    15   11  ;              27  Semicolon   
  54    16    5  repeat         10  Repeat      
  55    17    9  J              29  Identifier  id#4
  56    17   11  >>             16  Assign      
  57    17   14  1              30  Number      1
  58    17   15  ;              27  Semicolon   
  59    18    9  repeat         10  Repeat      
  60    19   13  X              29  Identifier  id#5
  61    19   15  >>             16  Assign      
  62    19   18  X              29  Identifier  id#5
  63    19   20  +              17  Plus        
  64    19   22  1              30  Number      1
  65    19   23  ;              27  Semicolon   
  66    20   13  J              29  Identifier  id#4
  67    20   15  >>             16  Assign      
  68    20   18  J              29  Identifier  id#4
  69    20   20  +              17  Plus        
  70    20   22  1              30  Number      1
  71    20   23  ;              27  Semicolon   
  72    21    9  until          11  Until       
  73    21   15  (              25  LParen      
  74    21   16  J              29  Identifier  id#4
  75    21   18  gt             15  Gt          
  76    21   21  B              29  Identifier  id#2
  77    21   22  )              26  RParen      
  78    21   23  ;              27  Semicolon   
  79    22    9  I              29  Identifier  id#3
  80    22   11  >>             16  Assign      
  81    22   14  I              29  Identifier  id#3
  82    22   16  +              17  Plus        
  83    22   18  1              30  Number      1
  84    22   19  ;              27  Semicolon   
  85    23    5  until          11  Until       
  86    23   11  (              25  LParen      
  87    23   12  I              29  Identifier  id#3
  88    23   14  gt             15  Gt          
  89    23   17  A              29  Identifier  id#1
  90    23   18  )              26  RParen      
  91    23   19  ;              27  Semicolon   
  92    24    5  output          6  Output      
  93    24   12  X              29  Identifier  id#5
  94    24   13  ;              27  Semicolon   
  95    25    1  end             3  End         
  96    26    1  <EOF>          32  EndOfFile   

IDENTIFIER TABLE
   0  Cy
   1  A
   2  B
   3  I
   4  J
   5  X

CONSTANT TABLE
   0  1
   1  0
