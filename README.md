# Chip Subsystem Configuration Simulator

This is a small C++17 demonstration project that keeps multiple example chip
variants and their subsystem configuration profiles together in one source
tree. It prints a runtime status snapshot, detailed hardware profiles for
CHIP1 through CHIP12 plus CHIP100 using the CHIP1 baseline profile, and a short
simulated run. The same report is written to a log file. For a real chip
program, the recommended starting point is a separate configuration repository
for each chip; see
[Recommended repository approach](#recommended-repository-approach).

## Video walkthrough

[Watch the project walkthrough](https://drive.google.com/file/d/14qChAybgUHdF-2nlR6GAMLH16pwaHzhI/view?usp=sharing).

> **Framework intent:** This project is intended to provide a shared
> configuration and validation framework for generic SystemC or C++ chip
> subsystem models. Model owners can supply and maintain their models, while
> chip-specific profiles configure and exercise those models. This repository
> demonstrates multiple variants together for convenience; production chip
> programs should normally keep each chip's configuration in its own
> repository. The goal is to support early
> configuration, tuning, and validation before the final chip implementation
> is available. This repository currently contains a demo configuration
> simulator; integration with real SystemC/C++ models and validation tests
> would be added as those models are delivered.

## Recommended repository approach

The simulator in this repository puts twelve illustrative chip profiles in a
single project so they can be compared in one demo. In a larger program,
changing configurations for several chips in the same repository can make
ownership, reviews, releases, and the impact of a change harder to follow.
Prefer one configuration repository per chip, with all of that chip's
subsystem settings, validation assets, and documentation together.

This separation makes each chip's baseline, history, approvals, and release
version explicit. It also limits accidental changes to unrelated chips and
makes it easier for a team to understand which configuration it owns. A
chip-specific repository is not a reason to copy shared models independently:
keep common models or templates in a shared, versioned location and record the
exact version each chip uses. Update that version deliberately and validate
each affected chip.

### Getting started with a chip-specific repository

1. Create a repository for one chip and give it a clear chip name and owner.
2. Add that chip's baseline configuration, subsystem dependencies, model and
   tool versions, and the assumptions or limitations behind its settings.
3. Keep the validation tests, representative workloads, and instructions to
   reproduce results alongside the configuration.
4. Require configuration changes to include their rationale and validation
   results in review. Tag or release known-good baselines so they can be
   reproduced.
5. When a shared model or template changes, update its pinned version in each
   affected chip repository and review the resulting validation separately.

This demo continues to show how multiple profiles can be represented in one
tree; its layout is not a requirement for organizing production chip
configurations.

## Understanding the Work: Ramp-Up and Knowledge Enablement

When engineers join semiconductor organizations, they may begin with limited
knowledge of a chip architecture, model, parameter, or methodology. It is
common to receive guidance such as changing a knob or trying a particular
value before fully understanding the parameter's purpose. A strong learning
process starts by asking what the parameter represents, how it affects the
chip or subsystem, which workload or configuration it influences, and what
result should be expected.

- **Learn the meaning, not only the command:** Engineers should have access to
  the model description, parameter range, dependencies, interfaces, assumptions,
  and validation status. Knowing why a setting matters helps teams choose it
  confidently instead of treating it as a hidden recipe.
- **Use trusted sources:** Public search, internal documentation, datasheets,
  product white papers, application notes, model guides, release notes, and
  technical forums can all support initial ramp-up and independent learning.
  These resources are primarily for understanding and developing, not as a
  substitute for formal implementation or verification ownership.
- **Encourage transparent support:** Some discussions or team environments may
  make information difficult to obtain or unclear to share. Clear model
  ownership, documented examples, open enablement material, and office hours
  help replace information barriers with repeatable learning and collaboration.
- **Application engineering and methodology knowledge:** Application engineers,
  enablement teams, execution engineers, and methodology owners need practical
  knowledge of the tools, models, configurations, and workflows they support.
  This knowledge is directly relevant to product quality, even when they are
  not implementing final RTL or physical design.
- **Rights and responsibility:** Enablement and execution team members have the
  right to understand the work they are supporting and to ask questions about
  purpose, behavior, expected metrics, risks, and limitations. Understanding
  the work improves troubleshooting, communication, and confidence.
- **Ramp-up through self-learning:** Engineers can read the documentation,
  run small examples, inspect model parameters, compare baseline and changed
  configurations, and document what was learned. Curiosity and independent
  investigation should be encouraged alongside team guidance.
- **Build a reusable knowledge base:** Teams should preserve parameter
  explanations, example configurations, common mistakes, model limitations,
  links to trusted references, and escalation paths. A shared knowledge base
  makes onboarding easier and avoids repeated dependence on informal guidance.

The goal is not merely to complete a task, but to understand it well enough to
explain the assumptions, evaluate the result, reproduce it, and help another
engineer do the same.

> **Caution: learning and knowledge access are professional rights, not
> weaknesses.** No engineer should face disrespectful treatment, unfair
> information blocking, or an unsafe environment for asking a technical
> question. Transparent learning, fair enablement, and respectful knowledge
> sharing should be a global expectation and a practical mandate across
> semiconductor teams. Curiosity, questioning, and independent learning help
> engineers perform, grow, and protect the quality of the work. Team leads and
> organizations should provide accurate references, clear model ownership,
> supported escalation paths, and a culture where seeking understanding is
> encouraged rather than discouraged.
>
> Engineering growth should follow a clear and supported progression. During
> the initial two-to-three-year ramp-up, engineers will commonly develop the
> responsibilities of an execution engineer or enablement engineer. This stage
> has its own learning curve: engineers may need to read and understand model
> code, configuration code, scripts, documentation, and examples written by
> experienced team members because no one can understand every subsystem or
> implementation detail immediately.
>
> Engineers can move to the next learning phase through regular reviews,
> practical assignments, guided code reading, wider model exposure, and
> demonstrated understanding. Additional responsibility should be assigned
> gradually, only after the necessary knowledge, tools, safety boundaries, and
> mentoring support are available. This next stage should introduce more
> ownership, independent analysis, documentation, reviews, and limited
> customer or stakeholder interaction as appropriate.
>
> Mentoring should remain continuous at every stage. Managers and senior
> engineers should set achievable expectations, explain the purpose and impact
> of the work, provide examples and feedback, make learning resources available,
> and create regular check-ins for progress, challenges, and career growth.
> Independent learning is encouraged, but it should complement, not replace,
> responsible guidance from experienced team members.

## Commercial Tooling Considerations

For larger, production chip programs, companies may evaluate commercial
virtual-platform and EDA tools. Product availability and features vary by
vendor and license.

- **Open-source alternative:** Companies may also evaluate gem5, an open-source
  system architecture and full-system simulator, for processor and system
  modeling. gem5 may be combined with custom or in-house infrastructure when
  commercial platform features, GUI workflows, or vendor support are not
  required.
- **Example vendors:** Synopsys (Virtualizer), Cadence, Siemens EDA, and
  Mirabilis Design.
- **Graphical workflows:** Tools may provide graphical platform assembly,
  reusable models or IP, and centralized configuration and override management.
- **Chip-variant maintenance:** Settings can be easier to discover and maintain
  as the number of chip variants grows, compared with manual overrides across
  many source files.
- **Scale and reuse:** A commercial platform approach can help teams maintain
  20 to 30 or more chip variants while reusing shared subsystems, models, and
  proven configurations. Differences can be managed as controlled overrides
  instead of duplicating and independently maintaining many chip-specific
  source trees.
- **Simulation and automation:** Tools may integrate simulation, regression,
  and CI/CD workflows for advanced validation and repeatable testing.
- **Parallel team collaboration:** With appropriate licensing and project
  setup, multiple engineers may work concurrently on the same chip program
  from different views, such as architecture, subsystem configuration, and
  verification.
- **Shared consistency:** Teams can work from shared models and configuration
  data, while the available views and collaboration workflows vary by product
  and license.
- **Model release and integration:** Models can be released with controlled
  versions and package metadata, making updates and integration into chip
  configurations simpler and more consistent.
- **Application engineering support:** Companies may work with the vendor's
  application engineers to simplify the development process and arrive at a
  cleaner, well-integrated solution tailored to their chip program.
- **Integrated FPGA suites:** Intel Quartus and AMD Vivado are examples of
  integrated FPGA design suites. They serve a related but different design
  workflow and are not direct equivalents to virtual-platform tools.
- **Tool evaluation:** Commercial products differ in scope and features, so
  teams should evaluate them against their own workflows and requirements.

This repository is a lightweight demonstration framework, not a replacement
for commercial virtual-platform or EDA tools.

## Example: gem5

gem5 is an open-source system architecture and full-system simulator that can
support processor, memory, interconnect, and subsystem modeling. Its Python
configuration scripts can assemble a system from reusable components and
connect modeled blocks to create different chip and platform variants. gem5
can provide a simpler way to reuse existing configurations and extend a shared
chip base instead of recreating the complete system for every new variant.

- **Reusable models:** gem5 can use shared processor, cache, memory, device,
  and interconnect configurations across multiple simulation platforms.
- **Release and package workflows:** Teams can package released models and
  supporting configuration scripts for reuse in later chip designs.
- **Easy platform assembly:** Python-based system descriptions allow models to
  be selected, parameterized, and connected with consistent interfaces.
- **Reusable chip base:** A common base configuration can be maintained and
  extended for 20 to 30 or more chip variants through controlled overrides and
  feature options.
- **Community ecosystem:** Existing gem5 resources and in-house infrastructure
  may provide many modeling capabilities, although integration, GUI assembly,
  support, and CI/CD workflows generally require project-specific setup.

## Example: Synopsys Virtualizer

[Synopsys Virtualizer](https://www.synopsys.com/verification/virtual-prototyping/virtualizer.html#virtualnativeexecution)
is an example of a commercial virtual prototyping platform. It can provide a
richer development experience through a broad model ecosystem and established
workflows for processor, peripheral, and system integration.

- **Model library and reuse:** Teams can use available TLM and peripheral
  models, while preserving and reusing proven models across multiple chip
  designs.
- **Custom model integration:** Engineers can build their own C++, SystemC, or
  other supported models and integrate them into Virtualizer instead of
  rebuilding a platform independently for every variant.
- **CI/CD regression:** Virtual platforms can connect to automated regression
  workflows and tools such as GitLab, Jenkins, Docker, and Kubernetes.
- **Additional resources:** Use the following Synopsys resources for
  documentation, webinars, model libraries, product information, and technical
  guidance:
  - [Virtual prototyping overview](https://www.synopsys.com/verification/virtual-prototyping.html)
  - [Virtualizer overview and native execution](https://www.synopsys.com/verification/virtual-prototyping/virtualizer.html#virtualnativeexecution)
  - [Virtualizer model library](https://www.synopsys.com/verification/virtual-prototyping/virtualizer-models.html)
  - [Virtualizer datasheet](https://www.synopsys.com/content/dam/synopsys/gated-assets/verification/virtualizer_ds.pdf)
  - [Platform Architect overview](https://www.synopsys.com/verification/virtual-prototyping/platform-architect.html)
  - [Platform Architect model library](https://www.synopsys.com/verification/virtual-prototyping/platform-architect-models.html)
  - [Performance modeling reference PDF: Synopsys Platform Architect](./docs/pdfs/Performance_Modelling_Synopsys_Tool_New.pdf)

![Synopsys Virtualizer TLM model library and ecosystem](docs/images/synopsys-virtualizer-model-library.png)

![Synopsys Virtualizer native execution features](docs/images/synopsys-virtualizer-native-execution.png)

![Synopsys Virtualizer CI/CD regression features](docs/images/synopsys-virtualizer-ci-cd-regression.png)

## Performance Modelling: Synopsys Platform Architect

The Synopsys Platform Architect approach helps execution and enablement teams
replace fragmented manual feedback loops with a clear, repeatable way to
model, run, analyze, and communicate SoC performance. It improves understanding
of models and system behavior while giving stakeholders a consistent view of
performance evidence.

- **Synopsys framework:** Platform Architect provides a structured environment
  for assembling performance models, running workloads, comparing
  configurations, and presenting results. This reduces avoidable process
  complexity and makes architectural trade-offs easier to understand.
- **Customer and stakeholder transparency:** Semiconductor customers can
  review documented performance metrics, workload coverage, requirements, and
  agreed scenarios before ASIC implementation proceeds toward tapeout.
- **Early decision support:** Performance results can serve as a constructive
  go/no-go review mechanism for project stakeholders and chip customers. Early
  visibility helps identify risks and guide architectural changes before costly
  implementation stages.
- **Customer-visible workload execution:** Customers and project teams can run
  approved workloads or upload their own representative workloads to check
  metrics, validate assumptions, and compare configurations.
- **Architecture dashboards:** Dashboards can present SoC and model details,
  scenario results, requirements status, sensitivity analysis, and summary
  metrics in a form that is useful to architects, managers, customers, and
  enablement teams.
- **Fast configuration exploration:** Teams can duplicate an existing
  configuration, adjust parameters, and rerun selected workloads without
  starting a long feedback or approval cycle.
- **Controlled collaboration:** Role-based access and shared dashboards help
  project stakeholders, SoC architects, and enablement teams collaborate around
  the same performance data while protecting confidential workloads.
- **Performance Modeling PDK:** In the same way that a process PDK supports
  physical design, a performance-modeling PDK can collect requirements, KPIs,
  supported workloads, executable models, scripts, data, and validated starting
  configurations for repeatable exploration.
- **Repeatable enablement:** Packaged models and dashboards reduce the effort
  needed for teams to understand, reproduce, and extend performance analysis.
  This supports onboarding, internal learning, execution engineering, and
  customer enablement.

### Importance of Performance Modelling and Chip Impact

These examples show how performance modelling connects product requirements,
architecture decisions, implementation choices, and final chip outcomes.

1. ![Platform Architect performance modelling impact 14](docs/images/Platform_Architect_Performance_Modelling_14.png)
2. ![Platform Architect performance modelling impact 13](docs/images/Platform_Architect_Performance_Modelling_13.png)
3. ![Platform Architect performance modelling impact 12](docs/images/Platform_Architect_Performance_Modelling_12.png)
4. ![Platform Architect performance modelling impact 11](docs/images/Platform_Architect_Performance_Modelling_11.png)

### Workloads and Performance Metrics

These examples show scenario setup, model parameterization, workload execution,
configuration exploration, and the resulting performance and sensitivity metrics.

1. ![Platform Architect workload metrics 7](docs/images/Platform_Architect_Performance_Modelling_07.png)
2. ![Platform Architect workload metrics 4](docs/images/Platform_Architect_Performance_Modelling_04.png)
3. ![Platform Architect workload metrics 5](docs/images/Platform_Architect_Performance_Modelling_05.png)
4. ![Platform Architect workload metrics 6](docs/images/Platform_Architect_Performance_Modelling_06.png)
5. ![Platform Architect workload metrics 3](docs/images/Platform_Architect_Performance_Modelling_03.png)
6. ![Platform Architect workload metrics 2](docs/images/Platform_Architect_Performance_Modelling_02.png)
7. ![Platform Architect workload metrics 1](docs/images/Platform_Architect_Performance_Modelling_01.png)
8. ![Platform Architect workload metrics 8](docs/images/Platform_Architect_Performance_Modelling_08.png)

### Dashboards, Transparency, and Stakeholder Collaboration

These dashboards provide a transparent view of SoC metrics, configuration
status, sensitivity analysis, requirements coverage, and stakeholder
collaboration.

1. ![Platform Architect transparent dashboard 9](docs/images/Platform_Architect_Performance_Modelling_09.png)
2. ![Platform Architect transparent dashboard 10](docs/images/Platform_Architect_Performance_Modelling_10.png)
3. ![Platform Architect transparent dashboard 11](docs/images/Platform_Architect_Performance_Modelling_11.png)

## Example: Mirabilis VisualSim Architect

Mirabilis VisualSim Architect is another example of a graphical modeling
environment for assembling and analyzing complete systems. Released models
can be treated as reusable building blocks that are added to a platform,
configured with their parameters, and connected to other blocks through simple
interfaces.

- **Plug-and-play model use:** Once a model is released and packaged, it can
  be opened in an application or model library and reused without rebuilding
  the implementation for every chip.
- **Easy block connection:** Parameterized blocks, graphical schematics, and
  modeled interfaces make it easier to connect processors, memory, PCIe,
  traffic sources, analysis outputs, and custom components.
- **Reusable chip platforms:** The same modeling approach can be used to create
  a reusable base chip and then add or replace blocks for 20 to 30 or more
  variants with controlled differences.
- **Model construction:** Models can be developed from conceptual block
  diagrams and moved through abstraction levels, from statistical and
  transaction-level behavior to cycle-accurate or detailed implementation.
- **Trade-off analysis:** Designers can vary parameters, stimulate the system,
  and compare performance, power, and functional behavior across proposed
  architectures.

![Mirabilis VisualSim PCIe system example](docs/images/mirabilis-pcie-system.png)

![Mirabilis VisualSim multi-lane architecture](docs/images/mirabilis-multi-lane-architecture.png)

![Mirabilis VisualSim modeling and analysis](docs/images/mirabilis-modeling-and-analysis.png)

![Mirabilis VisualSim model-building approach](docs/images/mirabilis-model-building.png)

### Reuse in Mirabilis VisualSim

The application and library views below illustrate how released models can be
reused from a shared model collection. This makes the creation of a reusable
chip platform simpler while preserving consistent interfaces and configurable
model parameters.

![Mirabilis VisualSim reuse and library workbench](docs/images/mirabilis-reuse-workbench.png)

## Pre-Silicon Modelling and Chip Design Philosophy

The following principle summarizes how completed system work can be demonstrated,
teaching and delivery can be separated, and reusable technical assets can be
presented as a coherent solution.

![Mirabilis VisualSim design philosophy](docs/images/mirabilis-design-philosophy.png)

## Mirabilis Architect Model Descriptions

These model descriptions help engineers, enablement teams, and execution
engineering teams understand the purpose, parameters, interfaces, behavior,
and intended use of a released model. Semiconductor companies can apply this
approach consistently as part of model learning and development, with enough
documentation for teams to reuse, configure, validate, and integrate models
with less ambiguity.

- **Consistent model identity:** A model description should identify the
  model name, owner, supported architecture, release or version, source location,
  and compatibility constraints. This gives users a clear starting point and
  reduces uncertainty when selecting a model for a chip configuration.
- **Complete block overview:** The documentation should explain what the block
  represents, its role in the system, its expected inputs and outputs, and
  which real or abstract hardware behavior it models.
- **Parameter guidance:** Every configurable parameter should include a plain-
  language description, valid range or allowed values, default value, units,
  and the effect of changing it. Parameter information should distinguish
  required setup values from optional tuning values.
- **Interfaces and connections:** Users should be able to identify the ports,
  buses, data structures, clocks, control signals, and dependencies needed to
  connect the model to processors, memory, interconnects, devices, and analysis
  components.
- **Behavior and operation:** The description should explain normal operation,
  startup and shutdown behavior, timing, flow control, priority rules, error
  handling, and the transactions or messages exchanged with neighboring models.
- **Configuration examples:** Practical examples should show a baseline
  configuration, an integration example, common parameter combinations, and
  any required prerequisite blocks or global settings.
- **Validation and use limits:** The documentation should state the model's
  validation status, intended abstraction level, supported use cases, known
  limitations, and differences from final silicon or a higher-fidelity model.
- **Reusable delivery:** A release should include the model, a readable
  description, configuration templates, example systems, test cases, and
  release notes. Teams can then assemble, repeat, and extend model usage across
  multiple chips without recreating documentation or integration knowledge.
- **Enablement and learning:** Good descriptions help model owners, design
  engineers, verification engineers, execution teams, and application engineers
  learn a model in a consistent way. They also support training, peer review,
  troubleshooting, and controlled knowledge transfer between teams.
- **Maintenance and ownership:** Each model should have a named maintenance
  owner and a documented update process. Changes to parameters, interfaces,
  behavior, or release compatibility should be reflected in the description
  before the model is reused in another program.

The following examples show parameter editors, block documentation, interfaces,
bus and memory configurations, and PCIe model information. Together they
demonstrate the detail that can make a reusable model easier to find,
understand, configure, validate, and integrate.

1. ![Mirabilis Architect model description 1](docs/images/Mirabilis_Architect_Model_Description_1.png)
2. ![Mirabilis Architect model description 2](docs/images/Mirabilis_Architect_Model_Description_2.png)
3. ![Mirabilis Architect model description 3](docs/images/Mirabilis_Architect_Model_Description_3.png)
4. ![Mirabilis Architect model description 4](docs/images/Mirabilis_Architect_Model_Description_4.png)
5. ![Mirabilis Architect model description 5](docs/images/Mirabilis_Architect_Model_Description_5.png)
6. ![Mirabilis Architect model description 6](docs/images/Mirabilis_Architect_Model_Description_6.png)
7. ![Mirabilis Architect model description 7](docs/images/Mirabilis_Architect_Model_Description_7.png)
8. ![Mirabilis Architect model description 8](docs/images/Mirabilis_Architect_Model_Description_8.png)
9. ![Mirabilis Architect model description 9](docs/images/Mirabilis_Architect_Model_Description_9.png)

> **Note:** All chip specifications in this demo are illustrative sample
> values. They are not verified specifications for real hardware.

## Project layout

```text
.
|-- Audio/Audio_config.cpp
|-- Camera/Camera_config.cpp
|-- CPU/CPU_config.cpp
|-- DDR/DDR_config.cpp
|-- DSP/DSP_config.cpp
|-- GPU/GPU_config.cpp
|-- NSP/NSP_config.cpp
|-- PCIE/PCIE_config.cpp
|-- Video/Video_config.cpp
|-- Log/                         # Created when the simulator runs
|-- build/                       # Created by make
|-- main.cpp                     # Report generation and simulation
|-- subsystem_configs.hpp        # Subsystem configuration declarations
|-- Makefile
└-- README.md
```

In this demo, each subsystem or hardware block has its own source file, and
variants that share settings use combined conditions (for example,
`CHIP1 || CHIP4 || CHIP8`). This demonstrates multi-chip reporting in one
project. For production work, use one chip-specific repository rather than
extending these cross-chip conditions; share common models through explicitly
versioned dependencies.

## Build and run

Requirements: a C++17 compiler and `make`.

```sh
make          # Build build/chip_simulator
make run      # Build if needed, then report all thirteen chip profiles
make run CHIP=CHIP4  # Report only CHIP4
make clean    # Remove the generated binary
```

You can also select a profile by running the executable directly:

```sh
./build/chip_simulator CHIP4
```

`CHIP1` through `CHIP12` and `CHIP100` are accepted. CHIP100 uses the same
subsystem configuration as CHIP1. If no chip is selected, all thirteen profiles
are included in the report. The runtime status snapshot and simulation trace
are still printed in either mode.

The Makefile uses `c++` by default, with `-std=c++17 -Wall -Wextra -pedantic`.
You can override the compiler or flags, for example:

```sh
make CXX=clang++ CXXFLAGS="-std=c++17 -Wall -Wextra -pedantic"
```

On each run, the simulator creates `Log/` if necessary and writes the report
to a new timestamped file such as
`Log/subsystem_simulation_20261205_140000_123.log`. Existing logs are
preserved. The report is sent to both the terminal and the new log file. The
binary is written to `build/chip_simulator`.

## Report contents

The generated report contains:

1. A runtime status snapshot for CPU, DDR, Camera, Video, GPU, PCIE, NSP,
   Audio, and DSP.
2. Detailed subsystem settings for all thirteen chip profiles, including
   dependencies and feature/tuning options.
3. Three simulation cycles showing whether each subsystem operates normally,
   runs with load protection, processes at high load, or is skipped.

The runtime status snapshot and the chip capability profiles are separate:
the initial enabled/disabled states are demo runtime settings, while each
profile describes illustrative hardware capabilities.

### Runtime status snapshot

| Subsystem | Enabled | Mode | Load |
|---|---:|---|---:|
| CPU | Yes | Performance | 72% |
| DDR | Yes | Balanced | 68% |
| Camera | Yes | Balanced | 38% |
| Video | Yes | Performance | 84% |
| GPU | Yes | Performance | 91% |
| PCIE | Yes | Balanced | 42% |
| NSP | No | Power-saving | 0% |
| Audio | Yes | Power-saving | 24% |
| DSP | Yes | Balanced | 56% |

Load labels are assigned as follows: high at 80% or above, medium at 50-79%,
and low below 50%. An enabled subsystem at 90% load or above gets a load
warning. During simulation, the 90% protection check is evaluated before the
75% high-load check.

## Chip profile groups

Each group below shares the same settings in the subsystem source files.
The report prints each chip name separately.

### CHIP1, CHIP4, CHIP8

- **CPU:** ARMv8-A, 64-bit, 4 cores (2 performance + 2 efficiency), maximum
  2.4 GHz, L1/L2/L3 cache of 512 KB / 2 MB / 8 MB, LPDDR4X at 3200 MT/s,
  performance power profile. Turbo boost is adaptive, virtualization is
  disabled, and the thermal policy is balanced. Dependencies: platform clock,
  power, and memory services.
- **DDR:** LPDDR4X, 64-bit bus (4 x 16-bit channels), 3200 MT/s, up to 4 GB,
  25.6 GB/s peak bandwidth, ECC disabled, boot-time training, balanced power
  policy. Dependencies: CPU and system memory fabric.
- **Camera:** 12 MP, maximum 30 FPS, 10-bit pixels, 2-lane MIPI CSI-2, 64 MB
  image buffer, electronic stabilization. HDR is enabled, autofocus uses
  contrast detection, and the privacy indicator is enabled. Dependencies: CPU
  and GPU.
- **Video:** 64-bit data path, H.264 encode/decode, up to 1920x1080 at 30 FPS,
  one encoder instance, 8 GB/s memory bandwidth, secure decode disabled. HDR
  processing and protected playback are disabled; one parallel stream is
  configured. Dependencies: CPU, GPU, and Camera.
- **GPU:** 256 shader cores, 32-bit and 16-bit floating-point arithmetic,
  maximum 700 MHz, 4 GB shared-memory budget, Vulkan 1.1, balanced power
  profile. One async compute queue is configured, with coarse-grained
  preemption and standard thermal throttling. Dependencies: CPU and system
  memory.
- **PCIE:** PCIe 3.0 x4, approximately 4 GB/s one-way bandwidth, one root port,
  128-byte maximum payload, L1 ASPM supported, AER enabled and SR-IOV disabled.
  Dependencies: CPU and DDR.
- **NSP:** 4 TOPS, INT8 data, 256 MAC units, 2 MB local SRAM, quantized neural
  networks, low-power profile. Sparsity acceleration is disabled; one
  inference queue and model signature checking are enabled. Dependencies: CPU,
  DSP, and system memory.
- **Audio:** 2 input / 2 output channels, 24-bit PCM at 48 kHz, I2S and PDM,
  noise reduction and low-power wake word enabled. Echo cancellation is
  enabled, beamforming is disabled, and routing is standard stereo.
  Dependencies: CPU and DSP.
- **DSP:** 32-bit fixed-point / 32-bit floating-point, maximum 600 MHz, 4
  vector lanes, 512 KB local memory, standard firmware, balanced power
  profile. Vector instructions, two DMA channels, and normal real-time
  priority are configured. Dependencies: CPU and system memory.

### CHIP2, CHIP5, CHIP9

- **CPU:** ARMv9-A, 64-bit, 8 cores (4 performance + 4 efficiency), maximum
  2.8 GHz, L1/L2/L3 cache of 1 MB / 4 MB / 16 MB, LPDDR5 at 5500 MT/s,
  balanced power profile. Turbo boost is adaptive, virtualization is enabled,
  and the thermal policy is balanced. Dependencies: platform clock, power,
  and memory services.
- **DDR:** LPDDR5, 128-bit bus (8 x 16-bit channels), 5500 MT/s, up to 16 GB,
  88 GB/s peak bandwidth, inline error checking, boot-time training with stored
  calibration, balanced power with self-refresh. Dependencies: CPU and system
  memory fabric.
- **Camera:** 48 MP, maximum 60 FPS, 12-bit pixels, 4-lane MIPI CSI-2, 128 MB
  image buffer, optical and electronic stabilization. HDR and the privacy
  indicator are enabled; autofocus is hybrid. Dependencies: CPU and GPU.
- **Video:** 128-bit data path, H.264 and HEVC encode/decode, up to 3840x2160
  at 60 FPS, two encoder instances, 20 GB/s memory bandwidth, secure decode
  enabled. HDR processing and protected playback are enabled, with two
  parallel streams. Dependencies: CPU, GPU, and Camera.
- **GPU:** 512 shader cores, 32-bit and 16-bit floating-point arithmetic,
  maximum 950 MHz, 8 GB shared-memory budget, Vulkan 1.3, ray tracing
  supported, performance power profile. Two async compute queues, fine-grained
  preemption, and standard thermal throttling are configured. Dependencies:
  CPU and system memory.
- **PCIE:** PCIe 4.0 x8, approximately 16 GB/s one-way bandwidth, one root
  port, 256-byte maximum payload, L1 ASPM, AER and SR-IOV supported, hot-plug
  enabled. Dependencies: CPU and DDR.
- **NSP:** 12 TOPS, INT8 / FP16 data, 768 MAC units, 8 MB local SRAM,
  quantized and mixed-precision networks, performance power profile. Sparsity
  acceleration and model signature checking are enabled, with two concurrent
  inference queues. Dependencies: CPU, DSP, and system memory.
- **Audio:** 8 input / 8 output channels, 32-bit PCM at 96 kHz, I2S/PDM/TDM,
  multi-microphone noise reduction and spatial audio enabled. Echo
  cancellation and spatial routing are enabled; beamforming is supported.
  Dependencies: CPU and DSP.
- **DSP:** 64-bit fixed-point / 32-bit floating-point, maximum 900 MHz, 8
  vector lanes, 2 MB local memory, optimized firmware, performance power
  profile. Vector and saturating-math extensions, four DMA channels, and
  normal real-time priority are configured. Dependencies: CPU and system
  memory.

### CHIP3, CHIP6, CHIP10

- **CPU:** ARMv9-A, 64-bit, 12 cores (8 performance + 4 efficiency), maximum
  3.2 GHz, L1/L2/L3 cache of 1.5 MB / 6 MB / 24 MB, LPDDR5X at 7500 MT/s,
  high-performance power profile. Turbo boost and virtualization are enabled;
  thermal policy is performance-first. Dependencies: platform clock, power,
  and memory services.
- **DDR:** LPDDR5X, 128-bit bus (8 x 16-bit channels), 7500 MT/s, up to 32 GB,
  120 GB/s peak bandwidth, inline error correction, boot/resume recalibration,
  performance power with adaptive self-refresh. Dependencies: CPU and system
  memory fabric.
- **Camera:** 108 MP, maximum 120 FPS, 14-bit pixels, 4-lane MIPI CSI-2, 256
  MB image buffer, optical and electronic stabilization. Multi-frame HDR,
  phase-detection autofocus, and the privacy indicator are enabled.
  Dependencies: CPU and GPU.
- **Video:** 256-bit data path, H.264/HEVC/AV1 encode/decode, up to 7680x4320
  at 30 FPS, four encoder instances, 32 GB/s memory bandwidth, secure decode
  enabled. HDR and protected playback are enabled, with four parallel streams.
  Dependencies: CPU, GPU, and Camera.
- **GPU:** 1024 shader cores, 32-bit and 16-bit floating-point plus 8-bit
  integer arithmetic, maximum 1100 MHz, 16 GB shared-memory budget, Vulkan
  1.3, ray tracing supported, high-performance power profile. Four async
  compute queues, fine-grained preemption, and adaptive thermal throttling are
  configured. Dependencies: CPU and system memory.
- **PCIE:** PCIe 5.0 x16, approximately 64 GB/s one-way bandwidth, two root
  ports, 512-byte maximum payload, configurable ASPM, AER and SR-IOV supported,
  hot-plug enabled. Dependencies: CPU and DDR.
- **NSP:** 24 TOPS, INT8 / FP16 / BF16 data, 1536 MAC units, 16 MB local SRAM,
  quantized and mixed-precision networks, high-performance power profile.
  Sparsity acceleration and model signature checking are enabled, with four
  concurrent inference queues. Dependencies: CPU, DSP, and system memory.
- **Audio:** 16 input / 16 output channels, 32-bit PCM at 192 kHz, I2S/PDM/TDM,
  multi-microphone noise reduction and spatial audio enabled. Echo cancellation,
  multi-microphone beamforming, and spatial output routing are enabled.
  Dependencies: CPU and DSP.
- **DSP:** 64-bit fixed-point / 64-bit floating-point, maximum 1200 MHz, 16
  vector lanes, 4 MB local memory, high-throughput firmware, high-performance
  power profile. Vector and complex-math extensions, eight DMA channels, and
  high real-time priority are configured. Dependencies: CPU and system
  memory.

### CHIP7, CHIP11, CHIP12

- **CPU:** ARMv8-A, 64-bit, 6 cores (2 performance + 4 efficiency), maximum
  2.0 GHz, L1/L2/L3 cache of 768 KB / 3 MB / 12 MB, LPDDR4X at 4266 MT/s,
  low-power profile. Turbo boost is disabled, virtualization is enabled, and
  thermal policy is quiet. Dependencies: platform clock, power, and memory
  services.
- **DDR:** LPDDR4X, 64-bit bus (4 x 16-bit channels), 4266 MT/s, up to 8 GB,
  34.1 GB/s peak bandwidth, ECC disabled, boot-time training, low-power policy
  with deep self-refresh. Dependencies: CPU and system memory fabric.
- **Camera:** 16 MP, maximum 30 FPS, 10-bit pixels, 2-lane MIPI CSI-2, 32 MB
  image buffer, electronic stabilization. Power-saving HDR, contrast-detection
  autofocus, and the privacy indicator are configured. Dependencies: CPU and
  GPU.
- **Video:** 64-bit data path, H.264 encode/decode, up to 1920x1080 at 60 FPS,
  one encoder instance, 10 GB/s memory bandwidth, secure decode enabled. HDR
  processing is disabled; protected playback is enabled with one parallel
  stream. Dependencies: CPU, GPU, and Camera.
- **GPU:** 384 shader cores, 32-bit and 16-bit floating-point arithmetic,
  maximum 650 MHz, 6 GB shared-memory budget, Vulkan 1.2, low-power profile.
  One async compute queue, coarse-grained preemption, and power-saving thermal
  throttling are configured. Dependencies: CPU and system memory.
- **PCIE:** PCIe 3.0 x2, approximately 2 GB/s one-way bandwidth, one root port,
  128-byte maximum payload, L1.2 ASPM low-power state, AER enabled and SR-IOV
  disabled. Dependencies: CPU and DDR.
- **NSP:** 8 TOPS, INT8 data, 512 MAC units, 4 MB local SRAM, quantized neural
  networks, low-power profile. Sparsity acceleration is disabled; one
  inference queue and model signature checking are enabled. Dependencies: CPU,
  DSP, and system memory.
- **Audio:** 4 input / 4 output channels, 24-bit PCM at 48 kHz, I2S and PDM,
  noise reduction and low-power wake word enabled. Echo cancellation is
  enabled, beamforming is disabled, and routing is low-power stereo.
  Dependencies: CPU and DSP.
- **DSP:** 32-bit fixed-point / 32-bit floating-point, maximum 700 MHz, 4
  vector lanes, 1 MB local memory, low-latency firmware, low-power profile.
  Saturating-math extensions, two DMA channels, and power-saving real-time
  priority are configured. Dependencies: CPU and system memory.

## Source responsibilities

- `main.cpp` owns the runtime status snapshot, profile iteration, report
  formatting, log-file creation, and three-cycle simulation.
- `DDR/DDR_config.cpp` and `PCIE/PCIE_config.cpp` provide chip-specific memory
  controller and PCI Express link profiles.
- `subsystem_configs.hpp` declares the configuration functions shared by the
  entry point and subsystem sources.
- Each `<Subsystem>/<Subsystem>_config.cpp` contains the CHIP1-CHIP12 profiles
  and the CHIP100 profile, which uses the CHIP1 baseline, and returns the
  formatted configuration text for that subsystem.
- `Makefile` compiles `main.cpp` and all subsystem `.cpp` files into one
  executable.

## Adding or changing a chip profile in this demo

1. Decide which existing profile group the chip should share, or define a new
   profile.
2. Update the matching chip-name conditions in all nine block source files so
   the profile remains consistent across CPU, DDR, Camera, Video, GPU, PCIE,
   NSP, Audio, and DSP.
3. Keep dependencies and feature/tuning options aligned with the hardware
   configuration.
4. If adding a chip number beyond CHIP12, update the profile loop in
   `main.cpp`.
5. Build and verify the report:

   ```sh
   make clean
   make run
   ```

Unknown chip names currently return a subsystem-specific "no configuration
found" message.

For a production chip, make the change in that chip's own repository instead.
Update its configuration, record any shared-model version changes, and run
that repository's validation suite before accepting or releasing the change.
