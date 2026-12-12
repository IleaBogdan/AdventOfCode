def read_and_parse_file(file_path):
    lines=[]
    with open(file_path,"r")as file:
        lines=file.readlines()
    parsed=[]
    for line in lines:
        line=line.strip()[6:]
        # print(line,end="")
        cnd="true"
        if "if" in line:
            # contidion case
            line=line.split(" if ")
            cnd=line[1][4:].split(" ")
            line=line[0]
        if "acc"==line[:3]:
            # + operator
            parsed.append([[line[4],line[6:]],cnd])
        else:
            # - operator
            line=line.split(' - ')
            parsed.append([['-',line[0]],cnd])
    return parsed

def solve(acc,pd,rev=False):
    for d in pd:
        if d[1]!='true':
            if d[1][0]=='<':
                if acc >= int(d[1][1]):
                    continue
            else:
                if acc <= int(d[1][1]):
                    continue
        if d[0][0]=='+':
            if not rev:
                acc+=int(d[0][1])
            else:
                acc-=int(d[0][1])
        else:
            acc-=int(d[0][1])
            acc*=-1
            if not rev:
                pass
            else:
                pass
        # print(d,acc)
    return acc
def solve2(pd):
    # trecem prin toate si la fiecare if spawnam un element nou care e:
    # daca luam sau nu luam ifu ca true
    # dupa returnam cate astfel de valori diferite am obtinut
    for d in pd:
        pass
def main():
    pd=read_and_parse_file("date.in")
    p1=solve(2026,pd)
    print("Level 1:",p1)
    # print("Level 2:",solve(2026,pd[::-1],True))
    # for i in [412, 415, 416, 421, 422, 423, 424, 429, 430, 433, 438, 441, 442, 447, 448, 449, 450, 455, 456, 459, 460, 463, 464, 469, 470, 471, 472, 477, 478, 481, 486, 489, 490, 495, 496, 497, 498, 503, 504, 507]:
    #     print(solve(i,pd))
    # add=0
    # for i in range(1,p1+1):
    #     add+=1 if solve(i,pd)==2026 else 0
    # print("Level 2:",add)
    solve2(pd)

if __name__=="__main__":
    main()