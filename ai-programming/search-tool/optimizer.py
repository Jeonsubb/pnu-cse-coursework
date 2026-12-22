import random
import math
from setup import Setup


class Optimizer(Setup):
    def __init__(self):
        Setup.__init__(self)
        self._pType = 0   # Type of problem
        self._numExp = 0  # Total number of experiments

    def setVariables(self, parameters):
        Setup.setVariables(self, parameters)
        self._pType = parameters['pType']
        self._numExp = parameters['numExp']

    def getNumExp(self):
        return self._numExp

    def displayNumExp(self):
        print()
        print("Number of experiments:", self._numExp)

    def displaySetting(self):
        if self._pType == 1 and self._aType != 4 and self._aType != 6:
            print("Mutation step size:", self._delta)


class HillClimbing(Optimizer):
    def __init__(self):
        Optimizer.__init__(self)
        self._limitStuck = 0  # Max evaluations allowed for no improvement
        self._numRestart = 0         # Number of restart

    def setVariables(self, parameters):
        Optimizer.setVariables(self, parameters)
        self._limitStuck = parameters['limitStuck']
        self._numRestart = parameters['numRestart']

    def displaySetting(self):
        if self._numRestart > 1:
            print("Number of random restarts:", self._numRestart)
            print()
        Optimizer.displaySetting(self)
        if 2 <= self._aType <= 3:  # First-Choice, Stochastic
            print("Max evaluations with no improvement: {0:,} iterations"
                  .format(self._limitStuck))

    def run(self):
        pass

    def randomRestart(self, p):          # 'alg' is the chosen hill climber
        bestSolution, bestMinimum = None, float('inf')
        for _ in range(self._numRestart):
            p.randomInit()
            self.run(p)
            solution, value = p.getSolution(), p.getValue()
            if value < bestMinimum:
                bestSolution, bestMinimum = solution, value
        p.storeResult(bestSolution, bestMinimum)


class SteepestAscent(HillClimbing):
    def displaySetting(self):
        print()
        print("Search Algorithm: Steepest-Ascent Hill Climbing")
        print()
        HillClimbing.displaySetting(self)

    def run(self, p):
        current = p.randomInit()
        valueC = p.evaluate(current)
        while True:
            neighbors = p.mutants(current)
            best, bestValue = self.bestOf(neighbors, p)
            if bestValue >= valueC:  # No improvement
                break
            current, valueC = best, bestValue
        p.storeResult(current, valueC)

    def bestOf(self, neighbors, p):
        best = neighbors[0]
        bestValue = p.evaluate(best)
        for neighbor in neighbors[1:]:
            value = p.evaluate(neighbor)
            if value < bestValue:  # Smaller is better
                best, bestValue = neighbor, value
        return best, bestValue


class FirstChoice(HillClimbing):
    def displaySetting(self):
        print()
        print("Search Algorithm: First-Choice Hill Climbing")
        print()
        HillClimbing.displaySetting(self)

    def run(self, p):
        current = p.randomInit()
        valueC = p.evaluate(current)
        stuckCount = 0



        while stuckCount < self._limitStuck:
            nextSolution = p.randomMutant(current)
            nextValue = p.evaluate(nextSolution)



            if nextValue < valueC:  # Improvement
                current, valueC = nextSolution, nextValue
                stuckCount = 0
            else:
                stuckCount += 1



        p.storeResult(current, valueC)


class Stochastic(HillClimbing):
    def displaySetting(self):
        print()
        print("Search Algorithm: Stochastic Hill Climbing")
        print()
        HillClimbing.displaySetting(self)

    def run(self, p):
        current = p.randomInit()
        valueC = p.evaluate(current)
        stuckCount = 0
        while stuckCount < self._limitStuck:
            neighbors = p.mutants(current)
            nextSolution, nextValue = self.stochasticBest(neighbors, p)
            if nextValue < valueC:  # Improvement
                current, valueC = nextSolution, nextValue
                stuckCount = 0
            else:
                stuckCount += 1
        p.storeResult(current, valueC)

    def stochasticBest(self, neighbors, p):

        values = [p.evaluate(neighbor) for neighbor in neighbors]


        maxValue = max(values) + 1
        adjustedValues = [maxValue - value for value in values]


        total = sum(adjustedValues)


        randValue = random.uniform(0, total)


        cumulative = 0
        for i, weight in enumerate(adjustedValues):
            cumulative += weight
            if randValue <= cumulative:
                nextSolution = neighbors[i]
                nextValue = values[i]
                return nextSolution, nextValue


class GradientDescent(HillClimbing):
    def displaySetting(self):
        print()
        print("Search Algorithm: Gradient Descent")
        print()
        HillClimbing.displaySetting(self)
        print("Update rate:", self._alpha)
        print("Increment for calculating derivatives:", self._dx)

    def run(self, p):
        current = p.randomInit()
        valueC = p.evaluate(current)
        while True:
            grad = p.gradient(current, valueC)
            nextPoint = p.takeStep(current, grad)
            valueN = p.evaluate(nextPoint)
            if valueN >= valueC:  # No improvement
                break
            currentP, valueC = nextPoint, valueN
        p.storeResult(currentP, valueC)


class MetaHeuristics(Optimizer):
    def __init__(self):
        Optimizer.__init__(self)
        self._limitEval = 0     # Total # evaluations until temination
        self._whenBestFound = 0 # This is actually a result of experiment

    def setVariables(self, parameters):
        Optimizer.setVariables(self, parameters)
        self._limitEval = parameters['limitEval']

    def getWhenBestFound(self):
        return self._whenBestFound

    def displaySetting(self):
        Optimizer.displaySetting(self)
        print("Number of evaluations until termination: {0:,}"
              .format(self._limitEval))

    def run(self):
        pass


class SimulatedAnnealing(MetaHeuristics):
    def __init__(self):
        MetaHeuristics.__init__(self)
        self._numSample = 100  # Number of samples used to determine 
                               #  initial temperature
    def displaySetting(self):
        print()
        print("Search Algorithm: Simulated Annealing")
        print()
        MetaHeuristics.displaySetting(self)

    def run(self, p):
        current = p.randomInit()
        valueC = p.evaluate(current)
        best, valueBest = current, valueC
        t = self.initTemp(p)

        for _ in range(self._limitEval):
            nextSolution = p.randomMutant(current)
            valueN = p.evaluate(nextSolution)

            delta = valueN - valueC
            if delta < 0 or random.random() < math.exp(-delta / t):
                current, valueC = nextSolution, valueN

            if valueC < valueBest:
                best, valueBest = current, valueC

            t = self.tSchedule(t)

        p.storeResult(best, valueBest)

    def initTemp(self, p):  # To set initial acceptance probability to 0.5
        diffs = []
        for _ in range(max(self._numSample, 10)):  # 최소 10번 샘플링
            c0 = p.randomInit()
            v0 = p.evaluate(c0)
            c1 = p.randomMutant(c0)
            v1 = p.evaluate(c1)
            diffs.append(abs(v1 - v0))

        # 평균 차이값 계산
        if diffs:
            avgDiff = sum(diffs) / len(diffs)
        else:
            raise ValueError("No valid differences sampled. Check your sampling logic.")

        # 초기 온도 설정 (최소 온도 1.0 보장)
        t = max(avgDiff / math.log(2), 1.0)
        return t

    def tSchedule(self, t):

        return max(t * 0.95, 1e-10)

