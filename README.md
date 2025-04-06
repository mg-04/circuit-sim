# circuit-sim
Conductance $G = 1/R$, the inverse of resistance

Reference: https://www.ecircuitcenter.com/SpiceTopics/Overview/Overview.htm

## 0. DC Operating point analysis
Find the initial conditions (all 0)


## 1. Compute linear conductance for nonlinear/time-varying devices
### [Diodes](https://www.ecircuitcenter.com/SpiceTopics/Non-Linear%20Analysis/Non-Linear%20Analysis.htm)
$$i_D = a(e^{bv_D} - 1)$$
where a, b are constants

Companion model: turn diode into conductance $G_{eq}$ in parallel with current source $I_{eq}$ (not the same as $i_D$)
$$G_{eq} = \frac{di_D}{dv_D} = abe^{bv_D}$$
$$I_{eq} = I_{eq, prev} - G_{eq} v_D$$


### Inductors
[Companion model](https://circsimproj.blogspot.com/2009/07/companion-models.html):
$$G_{eq} = \frac{\Delta t}{2L}$$
$$I_{eq} = I_{eq, prev}  + G_{eq} v_L$$
Note that for inductors, $G_{eq}$ is constant, if the timestep $\Delta t$ is constant

### Capacitors
Similar companion model as the inductor

## 2. Load conductance into [nodal matrix](https://www.ecircuitcenter.com/SpiceTopics/Nodal%20Analysis/Nodal%20Analysis.htm)
$$G \cdot \vec{v} = \vec{I}$$

This is the same as $v = IR$. Conductance $G = 1/R$, the inverse of resistance

## 3. Solve the linear matrix
Done in hardware
- Gaussian elimination, or
- LRU decomposition  

Probably need pipelining!!


## 4. (if nonlinear) Update matrix for [nonlinear](https://www.ecircuitcenter.com/SpiceTopics/Non-Linear%20Analysis/Non-Linear%20Analysis.htm) components
!! Software or hardware?

For diodes, the only function we need is $\exp$. If a diode connects 2 nodes, we'll need to update the corresponding entry in $G$ and $\vec{I}$ after every iteration
- I'm thinking doing it in hardware
- After matrix solve, we'll design a module that takes a memory address of $G_{mn}$, and updates 
$$G_{mn, nxt} = a + be^{\vec{c}\vec{v}}$$
where a, b, **c** are constants, and written by software
- We need space to store a, b, and **c** for every $G_{mn}$ that we want to update
- This should't be too much, as long as there aren't too many diodes

Need to **repeat** 1-4 until the nonlinear estimate converges

## 5. Update matrix for time-varying components
The idea is [here](https://www.ecircuitcenter.com/SpiceTopics/Transient%20Analysis/Transient%20Analysis.htm) (similar as step 4), but I think this [trapezoidal formula](https://circsimproj.blogspot.com/2009/07/companion-models.html) is easier
- This timestep needs to be chosen *very* carefully
- Again, should the update part go in SW or HW?
    - Since $G_{eq}$ for L and C are constants, this update step would be easier than (4).

Working example: `companion-sim.c`
- Simulates an LRC circuit (linear) with companion models for L and C.
- Results consistent with Falstad

Then, advance the timestep
