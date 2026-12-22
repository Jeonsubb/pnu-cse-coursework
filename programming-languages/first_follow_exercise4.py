parsing_table = {
    'A': {
        'a': ['a', 'B'],
        'b': ['b'],
        'c': ['c', 'B', 'B']
    },
    'B': {
        'a': ['a', "B'"],
        'b': ['b', 'A']
    },
    "B'": {
        'a': ['B'], 
        'b': ['b']
    },
    'C': {
        'a': ['a', 'a', 'A'],
        'b': ['b'],
        'c': ['c', 'a', 'B']
    }
}

terminals = {'a', 'b', 'c', '$'}

def parse(input_string):
    input_tokens = list(input_string) + ['$']
    stack = ['$', 'A']  
    ip = 0

    print(f"{'STACK':<20}{'INPUT':<20}{'ACTION'}")

    while len(stack) > 0:
        top = stack[-1]
        current_token = input_tokens[ip]

        print(f"{''.join(stack):<20}{''.join(input_tokens[ip:]):<20}", end='')

        if top in terminals:
            if top == current_token:
                stack.pop()
                ip += 1
                print(f"match '{top}'")
            else:
                print(f" '{top}',  '{current_token}' 안됨")
                return
        else:
            if current_token in parsing_table.get(top, {}):
                rule = parsing_table[top][current_token]
                stack.pop()
                for symbol in reversed(rule):
                    if symbol != 'ε':
                        stack.append(symbol)
                print(f"{top} → {' '.join(rule)}")
            else:
                print(f"M[{top}, {current_token}] 안됨")
                return

    if current_token == '$':
        print(f"{'':<20}{'':<20} 파싱 성공")
    else:
        print("실패")


parse("acbb")  
