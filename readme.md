# Adaptive Network Routing and Congestion Simulation

## Overview

This project is a C++ based network routing and congestion simulation framework designed to study the behavior of different routing algorithms under varying traffic conditions and network topologies.

The simulator models:

* Dynamic packet routing
* Congestion-aware path selection
* Spike-aware adaptive routing
* Queue management
* Bandwidth limitations
* Poisson traffic generation
* Burst traffic scenarios
* Sparse and dense network topologies

The project compares the performance of three routing strategies:

1. Static Routing
2. Dynamic Congestion-Aware Routing
3. Spike-Aware Adaptive Routing

under realistic traffic conditions.

---

# Features

## Multiple Routing Algorithms

### Static Routing

* Traditional shortest-path routing
* Routes remain fixed throughout the simulation

### Dynamic Routing

* Edge costs change dynamically based on:

  * Queue occupancy
  * Bandwidth utilization
* Dijkstra recomputation triggered during congestion

### Spike-Aware Routing

* Detects sudden congestion spikes
* Penalizes rapidly congested links
* Uses smoothed edge-cost adaptation

---

# Realistic Traffic Modeling

The simulator supports multiple traffic models:

## Uniform Poisson Traffic

All flows generate packets with similar Poisson rates.

## Realistic Heterogeneous Traffic

Mix of:

* Light flows
* Heavy flows

This models real-world network behavior more accurately.

## Burst Traffic

Temporary traffic surges are introduced during simulation runtime to test:

* Congestion handling
* Routing adaptability
* Network stability

---

# Topology-Aware Analysis

The simulator automatically generates random connected network topologies.

Experiments can be performed on:

* Sparse networks
* Dense networks
* Highly dense networks

One of the major observations from the simulation is:

* In sparse topologies, all routing algorithms behave similarly because path diversity is limited.
* In dense topologies, adaptive routing algorithms significantly outperform static routing due to the availability of alternate paths.

This demonstrates the importance of topology in adaptive routing performance.

---

# Congestion and Queue Modeling

The simulation models:

* Finite queue capacities
* Packet drops
* Link bandwidth limitations
* Packet transmission scheduling
* Queue growth behavior
* Congestion propagation

This creates realistic network behavior under heavy traffic conditions.

---

# Spike Detection Mechanism

The spike-aware algorithm detects sudden queue growth using:

QueueJump = |CurrentQueue - PreviousQueue| / MaxQueueSize

If congestion spikes rapidly:

* edge cost is increased
* routing adapts dynamically
* traffic is redirected away from unstable regions

This introduces predictive congestion avoidance behavior.

---

# Algorithms Used

## Dijkstra's Algorithm

Used for shortest path computation.

## Adaptive Edge Costing

Dynamic routing updates edge costs using:

Cost = BaseCost + QueueUtilization + BandwidthUtilization

Spike-aware routing additionally penalizes sudden congestion changes.

---

# Metrics Collected

The simulator tracks:

* Average packet delay
* Packet drops
* Congestion levels
* Queue utilization
* Routing behavior under bursts

Simulation results are written to:

data.txt

---


# Input Format

time nodes edges
flows

Example:

100 50 120
20

Where:

* 100 = simulation time
* 50 = number of routers
* 120 = number of edges
* 20 = number of traffic flows

---

# Major Experimental Findings

## Sparse Networks

* Adaptive routing provides limited improvement
* Few alternate paths exist
* Congestion becomes unavoidable on bottleneck links

## Dense Networks

* Dynamic and spike-aware routing outperform static routing significantly
* Traffic redistribution becomes possible
* Congestion handling improves considerably

## Burst Traffic

* Static routing suffers heavily
* Adaptive routing successfully avoids congested regions
* Spike-aware routing reacts faster to sudden congestion growth

---

# Strengths of the Project

* Realistic stochastic traffic modeling
* Multiple adaptive routing strategies
* Congestion-aware path recomputation
* Burst traffic simulation
* Topology-dependent performance analysis
* Queue and bandwidth constraints
* Emergent routing behavior under stress
* Modular simulation design

---

# Conclusion

This project demonstrates how adaptive routing algorithms behave under realistic traffic and congestion scenarios.

The simulation highlights the strong relationship between:

* topology density
* congestion dynamics
* routing adaptability

and shows that adaptive routing becomes significantly more effective as network path diversity increases.
