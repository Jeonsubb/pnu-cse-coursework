weighted_path(Start, End, Path, Cost) :-
    weighted_path_helper(Start,End,[Start],0,Path,Cost).
%첫 시작!

weighted_path_helper(End, End, Visited, CurrentCost, Path,CurrentCost) :-
    reverse(Visited,Path).
%기저조건

weighted_path_helper(Current, End, Visited, CurrentCost, Path, Cost) :-
    edge(Current,Next,Weight),
    \+member(Next,Weight),
    NewCost is CurrentCost + Weight,
    weighted_path_helper(Next,End,[Next|Visited],NewCost,Path,Cost).

