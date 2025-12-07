// lib/pages/logs_page.dart
import 'package:flutter/material.dart';

import '../services/bluetooth_service.dart';

class LogsPage extends StatelessWidget {
  const LogsPage({super.key});

  @override
  Widget build(BuildContext context) {
    final bt = BluetoothService();

    return Scaffold(
      appBar: AppBar(
        title: const Text('Arduino Logs'),
      ),
      body: Container(
        color: Colors.black,
        child: StreamBuilder<String>(
          stream: bt.lines,
          builder: (context, snapshot) {
            // We just show stream in a scrolling console.
            // For a full history, you could store lines in a List in a StatefulWidget.
            return ListView(
              padding: const EdgeInsets.all(8),
              children: [
                if (!bt.isConnected)
                  const Text(
                    'Not connected. Logs will appear here...\n',
                    style: TextStyle(color: Colors.white70),
                  ),
                if (snapshot.hasData)
                  Text(
                    snapshot.data!,
                    style: const TextStyle(
                      color: Colors.greenAccent,
                      fontFamily: 'monospace',
                      fontSize: 12,
                    ),
                  ),
              ],
            );
          },
        ),
      ),
    );
  }
}
