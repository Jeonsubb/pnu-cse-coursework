class Parser:
    def __init__(self, tokens):
        self.tokens = tokens
        self.pos = 0

    def current(self):
        return self.tokens[self.pos] if self.pos < len(self.tokens) else '$'

    def match(self, expected):
        if self.current() == expected:
            self.pos += 1
        else:
            raise SyntaxError(f" '{expected}',  '{self.current()}' 안됨")

    def parse_expr(self):
        self.parse_term()
        while self.current() in ('+', '-'):
            self.match(self.current())
            self.parse_term()

    def parse_term(self):
        self.parse_factor()
        while self.current() in ('*', '/'):
            self.match(self.current())
            self.parse_factor()

    def parse_factor(self):
        if self.current() in ('id', 'int_constant'):
            self.match(self.current())
        elif self.current() == '(':
            self.match('(')
            self.parse_expr()
            self.match(')')
        else:
            raise SyntaxError(f" '{self.current()}' 안됨")

    def parse(self):
        self.parse_expr()
        if self.current() == '$':
            print("성공")
        else:
            raise SyntaxError("실패")


try:
    
    tokens = ['id', '+', 'int_constant', '*', 'id']
    parser = Parser(tokens)
    parser.parse()
except SyntaxError as e:
    print(e)
