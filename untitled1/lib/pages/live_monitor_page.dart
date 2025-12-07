// lib/pages/live_monitor_page.dart
import 'package:flutter/material.dart';
import '../services/bluetooth_service.dart';
import '../widgets/stat_card.dart';

class LiveMonitorPage extends StatelessWidget {
  const LiveMonitorPage({super.key});

  @override
  Widget build(BuildContext context) {
    final bt = BluetoothService();

    return Scaffold(
      appBar: AppBar(
        title: const Text('Live Monitor'),
      ),
      body: Padding(
        padding: const EdgeInsets.all(14.0),
        child: Column(
          children: [
            ValueListenableBuilder(
              valueListenable: bt.machineState,
              builder: (context, state, _) {
                 return Column(
                  children: [
                    Row(
                      children: [
                        Expanded(
                          child: StatCard(
                            title: 'Weight (g)',
                            value: state.weight?.toStringAsFixed(1) ?? '--',
                            icon: Icons.scale,
                            color: Colors.teal,
                          ),
                        ),
                        const SizedBox(width: 10),
                        Expanded(
                          child: StatCard(
                            title: 'PS1',
                            value: state.ps1?.toStringAsFixed(1) ?? '--',
                            icon: Icons.speed,
                            color: Colors.blue,
                          ),
                        ),
                      ],
                    ),
                    const SizedBox(height: 10),
                    Row(
                      children: [
                        Expanded(
                          child: StatCard(
                            title: 'PS2',
                            value: state.ps2?.toStringAsFixed(1) ?? '--',
                            icon: Icons.speed_outlined,
                            color: Colors.deepPurple,
                          ),
                        ),
                        const SizedBox(width: 10),
                        Expanded(
                          child: StatCard(
                            title: 'Process',
                            value: state.processName ?? '--',
                            icon: Icons.medical_services_outlined,
                            color: Colors.indigo,
                          ),
                        ),
                      ],
                    ),
                    const SizedBox(height: 10),
                    if (state.stage != null || state.lastStatus != null)
                      Card(
                        child: Padding(
                          padding: const EdgeInsets.all(12.0),
                          child: Column(
                            crossAxisAlignment: CrossAxisAlignment.start,
                            children: [
                              const Text(
                                'Status',
                                style: TextStyle(
                                    fontWeight: FontWeight.bold, fontSize: 16),
                              ),
                              const SizedBox(height: 4),
                              if (state.stage != null)
                                Text('Stage: ${state.stage}'),
                              if (state.lastStatus != null)
                                Text('Message: ${state.lastStatus}'),
                              if (state.progress != null) ...[
                                const SizedBox(height: 6),
                                LinearProgressIndicator(
                                  value: (state.progress!.clamp(0, 100)) /
                                      100.0,
                                ),
                                const SizedBox(height: 4),
                                Text('${state.progress}% complete'),
                              ],
                            ],
                          ),
                        ),
                      ),
                    if (state.lastError != null) ...[
                      const SizedBox(height: 8),
                      Card(
                        color: Colors.red[50],
                        child: Padding(
                          padding: const EdgeInsets.all(10.0),
                          child: Row(
                            children: [
                              const Icon(Icons.error_outline, color: Colors.red),
                              const SizedBox(width: 8),
                              Expanded(
                                child: Text(
                                  state.lastError!,
                                  style: const TextStyle(color: Colors.red),
                                ),
                              ),
                            ],
                          ),
                        ),
                      ),
                    ],
                  ],
                );
              },
            ),
          ],
        ),
      ),
    );
  }
}
