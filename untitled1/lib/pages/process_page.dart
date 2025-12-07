// lib/pages/process_page.dart
import 'package:flutter/material.dart';

import '../services/bluetooth_service.dart';

class ProcessPage extends StatelessWidget {
  const ProcessPage({super.key});

  void _send(BuildContext context, String cmd) {
    final bt = BluetoothService();
    if (!bt.isConnected) {
      ScaffoldMessenger.of(context).showSnackBar(
        const SnackBar(content: Text('Please connect Bluetooth first.')),
      );
      return;
    }
    bt.sendLine(cmd);
  }

  @override
  Widget build(BuildContext context) {
    final bt = BluetoothService();
    final theme = Theme.of(context);

    return Scaffold(
      appBar: AppBar(
        title: const Text('Process Control'),
      ),
      body: Padding(
        padding: const EdgeInsets.all(14.0),
        child: Column(
          children: [
            ValueListenableBuilder(
              valueListenable: bt.machineState,
              builder: (context, state, _) {
                return Card(
                  child: Padding(
                    padding: const EdgeInsets.all(14.0),
                    child: Column(
                      crossAxisAlignment: CrossAxisAlignment.start,
                      children: [
                        const Text(
                          'Current Process',
                          style: TextStyle(
                              fontWeight: FontWeight.bold, fontSize: 16),
                        ),
                        const SizedBox(height: 6),
                        Text(
                          state.processName ?? 'No active process',
                          style: theme.textTheme.titleMedium,
                        ),
                        if (state.stage != null) ...[
                          const SizedBox(height: 4),
                          Text(
                            'Stage: ${state.stage}',
                            style: TextStyle(color: Colors.grey[700]),
                          ),
                        ],
                        const SizedBox(height: 8),
                        if (state.progress != null)
                          Column(
                            crossAxisAlignment: CrossAxisAlignment.start,
                            children: [
                              LinearProgressIndicator(
                                value: (state.progress!.clamp(0, 100)) / 100.0,
                              ),
                              const SizedBox(height: 4),
                              Text('${state.progress}% complete'),
                            ],
                          ),
                      ],
                    ),
                  ),
                );
              },
            ),
            const SizedBox(height: 16),
            Expanded(
              child: GridView.count(
                crossAxisCount: 2,
                crossAxisSpacing: 10,
                mainAxisSpacing: 10,
                childAspectRatio: 1.2,
                children: [
                  _processButton(
                    context,
                    label: 'Init Machine',
                    icon: Icons.power_settings_new,
                    color: Colors.indigo,
                    onTap: () => _send(context, 'init'),
                  ),
                  _processButton(
                    context,
                    label: 'Rinse',
                    icon: Icons.water_drop,
                    color: Colors.blue,
                    onTap: () => _send(context, 'rinse'),
                  ),
                  _processButton(
                    context,
                    label: 'Clean',
                    icon: Icons.cleaning_services,
                    color: Colors.orange,
                    onTap: () => _send(context, 'clean'),
                  ),
                  _processButton(
                    context,
                    label: 'Affusion',
                    icon: Icons.local_hospital,
                    color: Colors.purple,
                    onTap: () => _send(context, 'affusion'),
                  ),
                  _processButton(
                    context,
                    label: 'TBV Test',
                    icon: Icons.scale,
                    color: Colors.teal,
                    onTap: () => _send(context, 'test'),
                  ),
                  _processButton(
                    context,
                    label: 'Stop',
                    icon: Icons.stop_circle,
                    color: Colors.red,
                    onTap: () => _send(context, 'stop'),
                  ),
                ],
              ),
            ),
          ],
        ),
      ),
    );
  }

  Widget _processButton(
      BuildContext context, {
        required String label,
        required IconData icon,
        required Color color,
        required VoidCallback onTap,
      }) {
    return InkWell(
      borderRadius: BorderRadius.circular(16),
      onTap: onTap,
      child: Card(
        child: Padding(
          padding: const EdgeInsets.all(12.0),
          child: Column(
            mainAxisAlignment: MainAxisAlignment.center,
            children: [
              CircleAvatar(
                backgroundColor: color.withOpacity(0.12),
                foregroundColor: color,
                child: Icon(icon, size: 26),
              ),
              const SizedBox(height: 10),
              Text(
                label,
                textAlign: TextAlign.center,
                style:
                const TextStyle(fontSize: 14, fontWeight: FontWeight.w600),
              ),
            ],
          ),
        ),
      ),
    );
  }
}
