// lib/models/machine_state.dart
class MachineState {
  final double? weight;
  final double? ps1;
  final double? ps2;
  final String? processName;
  final String? stage;
  final int? progress; // 0–100
  final String? lastStatus;
  final String? lastError;

  const MachineState({
    this.weight,
    this.ps1,
    this.ps2,
    this.processName,
    this.stage,
    this.progress,
    this.lastStatus,
    this.lastError,
  });

  MachineState copyWith({
    double? weight,
    double? ps1,
    double? ps2,
    String? processName,
    String? stage,
    int? progress,
    String? lastStatus,
    String? lastError,
  }) {
    return MachineState(
      weight: weight ?? this.weight,
      ps1: ps1 ?? this.ps1,
      ps2: ps2 ?? this.ps2,
      processName: processName ?? this.processName,
      stage: stage ?? this.stage,
      progress: progress ?? this.progress,
      lastStatus: lastStatus ?? this.lastStatus,
      lastError: lastError ?? this.lastError,
    );
  }
}
