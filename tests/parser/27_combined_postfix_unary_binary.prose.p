Program
|  FunctionDeclaration
|  |  Start: (1:1) KW_FN(fn)
|  |  Name: 'main'
|  |  Type: None
|  |  Parameters: None
|  |  Body:
|  |  |  VariableDeclaration
|  |  |  |  Start: (2:5) IDENTIFIER(a)
|  |  |  |  IsConst: false
|  |  |  |  Name: 'a'
|  |  |  |  Type: None
|  |  |  |  Initializer:
|  |  |  |  |  (2:9) IDENTIFIER(objects)
|  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  Index
|  |  |  |  |  |  |  |  Start: (2:16) LBRACKET([)
|  |  |  |  |  |  |  |  BinaryExpression
|  |  |  |  |  |  |  |  |  Operator: OP_PLUS
|  |  |  |  |  |  |  |  |  Left:
|  |  |  |  |  |  |  |  |  |  (2:17) IDENTIFIER(index)
|  |  |  |  |  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  |  |  |  |  Right:
|  |  |  |  |  |  |  |  |  |  (2:25) LIT_INTEGER(1)
|  |  |  |  |  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  |  |  MemberAccess
|  |  |  |  |  |  |  |  Start: (2:27) DOT(.)
|  |  |  |  |  |  |  |  Member: 'child'
|  |  |  |  |  |  |  MemberAccess
|  |  |  |  |  |  |  |  Start: (2:33) DOT(.)
|  |  |  |  |  |  |  |  Member: 'getValue'
|  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  Start: (2:42) LPAREN(()
|  |  |  |  |  |  |  |  Arguments: None
|  |  |  VariableDeclaration
|  |  |  |  Start: (3:5) IDENTIFIER(b)
|  |  |  |  IsConst: false
|  |  |  |  Name: 'b'
|  |  |  |  Type: None
|  |  |  |  Initializer:
|  |  |  |  |  BinaryExpression
|  |  |  |  |  |  Operator: OP_STAR
|  |  |  |  |  |  Left:
|  |  |  |  |  |  |  UnaryExpression
|  |  |  |  |  |  |  |  Operator: (3:9) OP_MINUS(-)
|  |  |  |  |  |  |  |  Operand:
|  |  |  |  |  |  |  |  |  (3:10) IDENTIFIER(objects)
|  |  |  |  |  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  |  |  |  |  Index
|  |  |  |  |  |  |  |  |  |  |  |  Start: (3:17) LBRACKET([)
|  |  |  |  |  |  |  |  |  |  |  |  (3:18) IDENTIFIER(i)
|  |  |  |  |  |  |  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  |  |  |  |  |  |  MemberAccess
|  |  |  |  |  |  |  |  |  |  |  |  Start: (3:20) DOT(.)
|  |  |  |  |  |  |  |  |  |  |  |  Member: 'values'
|  |  |  |  |  |  |  |  |  |  |  Index
|  |  |  |  |  |  |  |  |  |  |  |  Start: (3:27) LBRACKET([)
|  |  |  |  |  |  |  |  |  |  |  |  (3:28) IDENTIFIER(j)
|  |  |  |  |  |  |  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  |  Right:
|  |  |  |  |  |  |  (3:33) LIT_INTEGER(2)
|  |  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  |  Postfix: None
|  |  |  VariableDeclaration
|  |  |  |  Start: (4:5) IDENTIFIER(c)
|  |  |  |  IsConst: false
|  |  |  |  Name: 'c'
|  |  |  |  Type: None
|  |  |  |  Initializer:
|  |  |  |  |  UnaryExpression
|  |  |  |  |  |  Operator: (4:9) OP_LOGICAL_NOT(!)
|  |  |  |  |  |  Operand:
|  |  |  |  |  |  |  (4:10) IDENTIFIER(foo)
|  |  |  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  |  |  Start: (4:13) LPAREN(()
|  |  |  |  |  |  |  |  |  |  Arguments: None
|  |  |  |  |  |  |  |  |  MemberAccess
|  |  |  |  |  |  |  |  |  |  Start: (4:15) DOT(.)
|  |  |  |  |  |  |  |  |  |  Member: 'state'
|  |  |  |  |  |  |  |  |  MemberAccess
|  |  |  |  |  |  |  |  |  |  Start: (4:21) DOT(.)
|  |  |  |  |  |  |  |  |  |  Member: 'enabled'
|  |  |  |  |  |  Postfix: None
|  |  |  VariableDeclaration
|  |  |  |  Start: (5:5) IDENTIFIER(d)
|  |  |  |  IsConst: false
|  |  |  |  Name: 'd'
|  |  |  |  Type: None
|  |  |  |  Initializer:
|  |  |  |  |  UnaryExpression
|  |  |  |  |  |  Operator: (5:9) OP_ADDRESS_OF(@)
|  |  |  |  |  |  Operand:
|  |  |  |  |  |  |  (5:10) IDENTIFIER(objects)
|  |  |  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  |  |  Index
|  |  |  |  |  |  |  |  |  |  Start: (5:17) LBRACKET([)
|  |  |  |  |  |  |  |  |  |  (5:18) IDENTIFIER(i)
|  |  |  |  |  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  |  |  |  |  MemberAccess
|  |  |  |  |  |  |  |  |  |  Start: (5:20) DOT(.)
|  |  |  |  |  |  |  |  |  |  Member: 'member'
|  |  |  |  |  |  Postfix: None
|  |  |  VariableDeclaration
|  |  |  |  Start: (6:5) IDENTIFIER(e)
|  |  |  |  IsConst: false
|  |  |  |  Name: 'e'
|  |  |  |  Type: None
|  |  |  |  Initializer:
|  |  |  |  |  UnaryExpression
|  |  |  |  |  |  Operator: (6:9) KW_MOVE(move)
|  |  |  |  |  |  Operand:
|  |  |  |  |  |  |  (6:14) IDENTIFIER(objects)
|  |  |  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  |  |  Index
|  |  |  |  |  |  |  |  |  |  Start: (6:21) LBRACKET([)
|  |  |  |  |  |  |  |  |  |  (6:22) IDENTIFIER(index)
|  |  |  |  |  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  |  Postfix: None
|  |  |  VariableDeclaration
|  |  |  |  Start: (7:5) IDENTIFIER(f)
|  |  |  |  IsConst: false
|  |  |  |  Name: 'f'
|  |  |  |  Type: None
|  |  |  |  Initializer:
|  |  |  |  |  (7:9) IDENTIFIER(foo)
|  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  Start: (7:12) LPAREN(()
|  |  |  |  |  |  |  |  Arguments:
|  |  |  |  |  |  |  |  |  (7:13) IDENTIFIER(bar)
|  |  |  |  |  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  |  |  |  |  Start: (7:16) LPAREN(()
|  |  |  |  |  |  |  |  |  |  |  |  Arguments:
|  |  |  |  |  |  |  |  |  |  |  |  |  (7:17) LIT_INTEGER(1)
|  |  |  |  |  |  |  |  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  |  |  |  |  (7:21) IDENTIFIER(baz)
|  |  |  |  |  |  |  |  |  |  Postfix:
|  |  |  |  |  |  |  |  |  |  |  Call
|  |  |  |  |  |  |  |  |  |  |  |  Start: (7:24) LPAREN(()
|  |  |  |  |  |  |  |  |  |  |  |  Arguments:
|  |  |  |  |  |  |  |  |  |  |  |  |  (7:25) LIT_INTEGER(2)
|  |  |  |  |  |  |  |  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  |  |  MemberAccess
|  |  |  |  |  |  |  |  Start: (7:28) DOT(.)
|  |  |  |  |  |  |  |  Member: 'items'
|  |  |  |  |  |  |  Index
|  |  |  |  |  |  |  |  Start: (7:34) LBRACKET([)
|  |  |  |  |  |  |  |  (7:35) LIT_INTEGER(3)
|  |  |  |  |  |  |  |  |  Postfix: None
|  |  |  |  |  |  |  MemberAccess
|  |  |  |  |  |  |  |  Start: (7:37) DOT(.)
|  |  |  |  |  |  |  |  Member: 'value'