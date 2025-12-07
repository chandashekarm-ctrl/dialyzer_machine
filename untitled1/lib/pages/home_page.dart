// lib/pages/home_page.dart
import 'package:flutter/material.dart';

import '../services/bluetooth_service.dart';
import '../widgets/stat_card.dart';
import 'bluetooth_page.dart';
import 'process_page.dart';
import 'live_monitor_page.dart';
import 'logs_page.dart';

class HomePage extends StatelessWidget {
  const HomePage({super.key});

  @override
  Widget build(BuildContext context) {
    final bt = BluetoothService();

    return Scaffold(
      appBar: AppBar(
        title: const Text('GK Dialyzer Controller'),
      ),
      body: SafeArea(
        child: Padding(
          padding: const EdgeInsets.all(14.0),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              // Greeting
              const Text(
                'Welcome, Operator',
                style: TextStyle(fontSize: 10, fontWeight: FontWeight.bold),
              ),
              const SizedBox(height: 2),
              Text(
                'Manage dialyzer reprocessing with safety and precision.',
                style: TextStyle(color: Colors.grey[600]),
              ),
              const SizedBox(height: 16),

              // Top status
              ValueListenableBuilder(
                valueListenable: bt.machineState,
                builder: (context, state, _) {
                  return Row(
                    children: [
                      Expanded(
                        child: StatCard(
                          title: 'Connection',
                          value: bt.isConnected ? 'Connected' : 'Not Connected',
                          icon: bt.isConnected
                              ? Icons.bluetooth_connected
                              : Icons.bluetooth_disabled,
                          color: bt.isConnected ? Colors.green : Colors.red,
                        ),
                      ),
                      const SizedBox(width: 10),
                      Expanded(
                        child: StatCard(
                          title: 'Last Process',
                          value: state.processName ?? '--',
                          icon: Icons.medical_services_outlined,
                          color: Colors.indigo,
                        ),
                      ),
                    ],
                  );
                },
              ),

              const SizedBox(height: 16),

              Expanded(
                child: GridView.count(
                  crossAxisCount: 2,
                  crossAxisSpacing: 5,
                  mainAxisSpacing: 5,
                  childAspectRatio: 1.1,
                  children: [
                    _menuCard(
                      context,
                      icon: Icons.bluetooth,
                      title: 'Bluetooth',
                      subtitle: 'Connect machine',
                      color: Colors.indigo,
                      onTap: () => _open(context, const BluetoothPage()),
                    ),
                    _menuCard(
                      context,
                      icon: Icons.play_circle_fill,
                      title: 'Processes',
                      subtitle: 'Rinse / Clean / TBV',
                      color: Colors.blue,
                      onTap: () => _open(context, const ProcessPage()),
                    ),
                    _menuCard(
                      context,
                      icon: Icons.monitor_heart,
                      title: 'Live Monitor',
                      subtitle: 'Weight & Status',
                      color: Colors.teal,
                      onTap: () => _open(context, const LiveMonitorPage()),
                    ),
                    _menuCard(
                      context,
                      icon: Icons.article,
                      title: 'Logs',
                      subtitle: 'Arduino output',
                      color: Colors.deepOrange,
                      onTap: () => _open(context, const LogsPage()),
                    ),
                  ],
                ),
              ),
            ],
          ),
        ),
      ),
    );
  }

  Widget _menuCard(
      BuildContext context, {
        required IconData icon,
        required String title,
        required String subtitle,
        required Color color,
        required VoidCallback onTap,
      }) {
    return InkWell(
      borderRadius: BorderRadius.circular(16),
      onTap: onTap,
      child: Card(
        child: Padding(
          padding: const EdgeInsets.all(14.0),
          child: Column(
            crossAxisAlignment: CrossAxisAlignment.start,
            children: [
              CircleAvatar(
                backgroundColor: color.withOpacity(0.12),
                foregroundColor: color,
                child: Icon(icon),
              ),
              const Spacer(),
              Text(
                title,
                style:
                const TextStyle(fontSize: 16, fontWeight: FontWeight.bold),
              ),
              const SizedBox(height: 4),
              Text(
                subtitle,
                style: TextStyle(color: Colors.grey[600], fontSize: 12),
              ),
            ],
          ),
        ),
      ),
    );
  }

  void _open(BuildContext context, Widget page) {
    Navigator.of(context).push(
      MaterialPageRoute(builder: (_) => page),
    );
  }
}
