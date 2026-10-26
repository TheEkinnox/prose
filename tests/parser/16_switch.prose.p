Program
|  FunctionDeclaration
|  |  Start: (1:1) KW_FN(fn)
|  |  Name: 'main'
|  |  Type: None
|  |  Parameters: None
|  |  Body:
|  |  |  SwitchStatement
|  |  |  |  Start: (3:5) KW_SWITCH(switch)
|  |  |  |  Expression:
|  |  |  |  |  (3:12) IDENTIFIER(value)
|  |  |  |  |  |  Postfix: None
|  |  |  |  Case 0
|  |  |  |  |  Is Fallthrough: false
|  |  |  |  |  Start: (4:9) KW_CASE(case)
|  |  |  |  |  Condition:
|  |  |  |  |  |  (4:14) LIT_INTEGER(1)
|  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  Body:
|  |  |  |  |  |  (5:13) IDENTIFIER(func1)
|  |  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  |  Start: (5:18) LPAREN(()
|  |  |  |  |  |  |  |  |  Arguments: None
|  |  |  |  Case 1
|  |  |  |  |  Is Fallthrough: false
|  |  |  |  |  Start: (6:9) KW_CASE(case)
|  |  |  |  |  Condition:
|  |  |  |  |  |  (6:14) LIT_INTEGER(2)
|  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  Body:
|  |  |  |  |  |  (7:13) IDENTIFIER(func2)
|  |  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  |  Start: (7:18) LPAREN(()
|  |  |  |  |  |  |  |  |  Arguments: None
|  |  |  |  Default:
|  |  |  |  |  Start: (8:9) KW_DEFAULT(default)
|  |  |  |  |  Body:
|  |  |  |  |  |  (9:13) IDENTIFIER(funcDefault)
|  |  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  |  Start: (9:24) LPAREN(()
|  |  |  |  |  |  |  |  |  Arguments: None
|  |  |  SwitchStatement
|  |  |  |  Start: (13:5) KW_SWITCH(switch)
|  |  |  |  Expression:
|  |  |  |  |  (13:12) IDENTIFIER(value)
|  |  |  |  |  |  Postfix: None
|  |  |  |  Case 0
|  |  |  |  |  Is Fallthrough: false
|  |  |  |  |  Start: (14:9) KW_CASE(case)
|  |  |  |  |  Condition:
|  |  |  |  |  |  (14:14) LIT_INTEGER(1)
|  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  Body:
|  |  |  |  |  |  (15:13) IDENTIFIER(func1)
|  |  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  |  Start: (15:18) LPAREN(()
|  |  |  |  |  |  |  |  |  Arguments: None
|  |  |  |  Case 1
|  |  |  |  |  Is Fallthrough: false
|  |  |  |  |  Start: (16:9) KW_CASE(case)
|  |  |  |  |  Condition:
|  |  |  |  |  |  (16:14) LIT_INTEGER(2)
|  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  Body:
|  |  |  |  |  |  (17:13) IDENTIFIER(func2)
|  |  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  |  Start: (17:18) LPAREN(()
|  |  |  |  |  |  |  |  |  Arguments: None
|  |  |  |  Default: None
|  |  |  SwitchStatement
|  |  |  |  Start: (21:5) KW_SWITCH(switch)
|  |  |  |  Expression:
|  |  |  |  |  (21:12) IDENTIFIER(value)
|  |  |  |  |  |  Postfix: None
|  |  |  |  Cases: None
|  |  |  |  Default:
|  |  |  |  |  Start: (22:9) KW_DEFAULT(default)
|  |  |  |  |  Body:
|  |  |  |  |  |  (23:13) IDENTIFIER(funcDefault)
|  |  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  |  Start: (23:24) LPAREN(()
|  |  |  |  |  |  |  |  |  Arguments: None
|  |  |  SwitchStatement
|  |  |  |  Start: (27:5) KW_SWITCH(switch)
|  |  |  |  Expression:
|  |  |  |  |  (27:12) IDENTIFIER(value)
|  |  |  |  |  |  Postfix: None
|  |  |  |  Case 0
|  |  |  |  |  Is Fallthrough: false
|  |  |  |  |  Start: (28:9) KW_CASE(case)
|  |  |  |  |  Condition:
|  |  |  |  |  |  (28:14) LIT_INTEGER(1)
|  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  Body:
|  |  |  |  |  |  Empty Block
|  |  |  |  Case 1
|  |  |  |  |  Is Fallthrough: false
|  |  |  |  |  Start: (29:9) KW_CASE(case)
|  |  |  |  |  Condition:
|  |  |  |  |  |  (29:14) LIT_INTEGER(2)
|  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  Body:
|  |  |  |  |  |  Empty Block
|  |  |  |  Default:
|  |  |  |  |  Start: (30:9) KW_DEFAULT(default)
|  |  |  |  |  Body:
|  |  |  |  |  |  Empty Block