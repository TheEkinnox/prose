Program
|  FunctionDeclaration
|  |  Start: (1:1) KW_FN(fn)
|  |  Name: 'main'
|  |  Type: None
|  |  Parameters: None
|  |  Body:
|  |  |  WhileStatement
|  |  |  |  Start: (3:5) KW_WHILE(while)
|  |  |  |  Condition:
|  |  |  |  |  (3:11) IDENTIFIER(condition)
|  |  |  |  |  |  Postfix: None
|  |  |  |  Body:
|  |  |  |  |  (4:9) IDENTIFIER(work)
|  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  Start: (4:13) LPAREN(()
|  |  |  |  |  |  |  |  Arguments: None
|  |  |  RepeatStatement
|  |  |  |  Start: (7:5) KW_REPEAT(repeat)
|  |  |  |  Condition:
|  |  |  |  |  (9:11) IDENTIFIER(finished)
|  |  |  |  |  |  Postfix: None
|  |  |  |  Body:
|  |  |  |  |  (8:9) IDENTIFIER(work)
|  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  Start: (8:13) LPAREN(()
|  |  |  |  |  |  |  |  Arguments: None
|  |  |  RepeatStatement
|  |  |  |  Start: (11:5) KW_REPEAT(repeat)
|  |  |  |  Condition:
|  |  |  |  |  (13:11) IDENTIFIER(finished)
|  |  |  |  |  |  Postfix: None
|  |  |  |  Body:
|  |  |  |  |  (12:9) IDENTIFIER(work)
|  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  Start: (12:13) LPAREN(()
|  |  |  |  |  |  |  |  Arguments: None
|  |  |  WhileStatement
|  |  |  |  Start: (17:5) KW_WHILE(while)
|  |  |  |  Condition:
|  |  |  |  |  (17:11) IDENTIFIER(condition)
|  |  |  |  |  |  Postfix: None
|  |  |  |  Body:
|  |  |  |  |  Empty Block
|  |  |  RepeatStatement
|  |  |  |  Start: (20:5) KW_REPEAT(repeat)
|  |  |  |  Condition:
|  |  |  |  |  (21:11) IDENTIFIER(finished)
|  |  |  |  |  |  Postfix: None
|  |  |  |  Body:
|  |  |  |  |  Empty Block
|  |  |  RepeatStatement
|  |  |  |  Start: (23:5) KW_REPEAT(repeat)
|  |  |  |  Condition:
|  |  |  |  |  (24:11) IDENTIFIER(finished)
|  |  |  |  |  |  Postfix: None
|  |  |  |  Body:
|  |  |  |  |  Empty Block