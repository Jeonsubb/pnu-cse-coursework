import random
import math

from setup import Setup


class Problem(Setup):
    def __init__(self):
        Setup.__init__(self)
        self._solution = []
        self._value = 0
        self._numEval = 0

        self._pFileName = ''
        self._bestSolution = []
        self._bestMinimum = 0
        self._avgMinimum = 0
        self._avgNumEval = 0
        self._sumOfNumEval = 0
        self._avgWhen = 0

    def setVariables(self, parameters):
        Setup.setVariables(self, parameters)
        self._pFileName = parameters['pFileName']
    
    def getSolution(self):
        return self._solution

    def getValue(self):
        return self._value

    def getNumEval(self):
        return self._numEval

    def resetNumEval(self):
        self._numEval = 0

    def randomInit(self):
        pass

    def evaluate(self):
        pass

    def mutants(self):
        pass

    def randomMutant(self, current):
        pass

    def describe(self):
        pass

    def storeResult(self, solution, value):
        self._solution = solution
        self._value = value

    def storeExpResult(self, results):
        self._bestSolution = results[0]
        self._bestMinimum = results[1]
        self._avgMinimum = results[2]
        self._avgNumEval = results[3]
        self._sumOfNumEval = results[4]
        self._avgWhen = results[5]

    def report(self):

        aType = self._aType
        if 1 <= aType <= 4:  # No need to take average for SA, GA
            print("Average number of evaluations: {0:,}" \
                  .format(round(self._avgNumEval)))

        if 5 <= aType <= 6:
            print("Average iteration of finding the best: {0:,}"
                  .format(self._avgWhen))

        print()
 
    def reportNumEvals(self):
        if 1 <= self._aType <= 4:
            print()
            print("Total number of evaluations: {0:,}"
                  .format(self._sumOfNumEval))



class Numeric(Problem):
    def __init__(self):
        super().__init__()
        self._expression = ''
        self._domain = []     # domain as a list
    
    def setVariables(self, parameters):
        with open(parameters['pFileName'], 'r') as file:
            self._expression = file.readline().strip()
            varNames, low, up = [], [], []
            for line in file:
                parts = line.split(',')
                varNames.append(parts[0].strip())
                low.append(float(parts[1].strip()))
                up.append(float(parts[2].strip()))
        self._domain = [varNames, low, up]

    def randomInit(self): # Return a random initial point as a list
        low, up = self._domain[1], self._domain[2]
        init = [random.uniform(low[i], up[i]) for i in range(len(low))]
        return init  # list of values

    def evaluate(self, current):
        self._numEval += 1
        for i, var in enumerate(self._domain[0]):
            exec(f"{var} = {current[i]}")
        expr = self._expression
        return eval(expr)

    def mutants(self, current):
        neighbors = []
        for i in range(len(current)):
            neighbors.append(self.mutate(current, i, self._delta))
            neighbors.append(self.mutate(current, i, -self._delta))
        return neighbors

    def mutate(self, current, i, d): ## Mutate i-th of 'current' if legal
        mutant = current[:]
        low, up = self._domain[1][i], self._domain[2][i]
        if low <= mutant[i] + d <= up:
            mutant[i] += d
        return mutant

    def randomMutant(self, current):
        i = random.randint(0, len(current) - 1)
        d = self._delta if random.choice([True, False]) else -self._delta
        return self.mutate(current, i, d)

    def takeStep(self, x, v): # Take gradient and make update if legal
        grad = self.gradient(x, v)
        xCopy = [x[i] - self._alpha * grad[i] for i in range(len(x))]
        if self.isLegal(xCopy):  # Check if 'xCopy' is within the domain
            return xCopy
        else:
            return x

    def gradient(self, x, v): # 'x' is a vector (list of valules)
        grad = []
        for i in range(len(x)):
            xCopy = x[:]
            xCopy[i] += self._dx
            partial = (self.evaluate(xCopy) - v) / self._dx
            grad.append(partial)
        return grad

    def isLegal(self, x):   # Check if 'x' is within the domain
        low, up = self._domain[1], self._domain[2]
        return all(low[i] <= x[i] <= up[i] for i in range(len(x))) or False

    def describe(self):
        print()
        print("Objective function:")
        print(self._expression)
        print("Search space:")
        varNames = self._domain[0] # domain: [VarNames, low, up]
        low = self._domain[1]
        up = self._domain[2]
        for i in range(len(low)):
            print(" " + varNames[i] + ":", (low[i], up[i]))

    def report(self):
        avgMinimum = round(self._avgMinimum, 3)
        print()
        print("Average objective value: {0:,}".format(avgMinimum))

        aType = self._aType
        if 1 <= aType <= 4:  # No need to take average for SA, GA
            print("Average number of evaluations: {0:,}" \
                  .format(round(self._avgNumEval)))

        if 5 <= aType <= 6:
            print("Average iteration of finding the best: {0:,}"
                  .format(self._avgWhen))

        print()
        print("Best solution found:")
        print(self.coordinate())  # Convert list to tuple
        print("Best value: {0:,.3f}".format(self._bestMinimum))

        if 1 <= self._aType <= 4:
            print()
            print("Total number of evaluations: {0:,}"
                  .format(self._sumOfNumEval))

    def coordinate(self):
        c = [round(value, 3) for value in self._bestSolution]
        return tuple(c)  # Convert the list to a tuple


class Tsp(Problem):
    def __init__(self):
        super().__init__()
        self._numCities = 0
        self._locations = []       # A list of tuples
        self._distanceTable = []

    def setVariables(self, parameters):
        with open(parameters['pFileName'], 'r') as file:
            self._numCities = int(file.readline().strip())  # 첫 번째 줄: 도시 수
            self._locations = [
                tuple(map(float, line.strip().replace("(", "").replace(")", "").split(',')))
                for line in file
            ]
            self.calcDistanceTable()

    def calcDistanceTable(self):
        self._distanceTable = [
            [
                math.sqrt((self._locations[i][0] - self._locations[j][0]) ** 2 +
                          (self._locations[i][1] - self._locations[j][1]) ** 2)
                for j in range(self._numCities)
            ]
            for i in range(self._numCities)
        ]


    def randomInit(self):   # Return a random initial tour
        init = list(range(self._numCities))
        random.shuffle(init)

        return init

    def evaluate(self, current):
        self._numEval += 1
        tourCost = sum(
            self._distanceTable[current[i]][current[i + 1]] for i in range(len(current) - 1)
        ) + self._distanceTable[current[-1]][current[0]]
        return tourCost



    def mutants(self, current): # Inversion only
        neighbors = []
        for i in range(len(current)):
            for j in range(i + 1, len(current)):
                neighbors.append(self.inversion(current, i, j))
        return neighbors

    def inversion(self, current, i, j):  ## Perform inversion
        mutant = current[:]
        while i < j:
            mutant[i], mutant[j] = mutant[j], mutant[i]
            i += 1
            j -= 1
        return mutant

    def randomMutant(self, current): # Inversion only
        i, j = sorted(random.sample(range(len(current)), 2))
        mutant = self.inversion(current, i, j)
        return mutant

    def describe(self):
        print()
        n = self._numCities
        print("Number of cities:", n)
        print("City locations:")
        locations = self._locations
        for i in range(n):
            print("{0:>12}".format(str(locations[i])), end = '')
            if i % 5 == 4:
                print()

    def report(self):
        avgMinimum = round(self._avgMinimum)
        print()
        print("Average tour cost: {0:,}".format(avgMinimum))
        aType = self._aType
        if 1 <= aType <= 4:  # No need to take average for SA, GA
            print("Average number of evaluations: {0:,}" \
                  .format(round(self._avgNumEval)))

        if 5 <= aType <= 6:
            print("Average iteration of finding the best: {0:,}"
                  .format(self._avgWhen))
        print("Best tour found:")
        self.tenPerRow()  # Print 10 cities per row
        print("Best tour cost: {0:,}" \
              .format(round(self._bestMinimum)))
        if 1 <= self._aType <= 4:
            print()
            print("Total number of evaluations: {0:,}"
                  .format(self._sumOfNumEval))

    def tenPerRow(self):
        solution = self._bestSolution
        for i in range(len(solution)):
            print("{0:>5}".format(solution[i]), end='')
            if i % 10 == 9:
                print()

