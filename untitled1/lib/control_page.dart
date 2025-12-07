// lib/control_page.dart
import 'dart:convert';

import 'package:flutter/material.dart';
import 'package:flutter_bluetooth_serial/flutter_bluetooth_serial.dart';

import 'services/bluetooth_service.dart';

class ControlPage extends StatefulWidget {
  const ControlPage({super.key});

  @override
  State<ControlPage> createState() => _ControlPageState();
}

class _ControlPageState extends State<ControlPage> {
  final BluetoothService _bt = BluetoothService();

  List<BluetoothDevice> _devices = [];
  BluetoothDevice? _selectedDevice;

  bool _connecting = false;
  bool _connected = false;

  final List<String> _log = [];
  double? _lastWeight;
  String? _currentProcess;
  String? _currentStage;
  int? _currentProgress;

  @override
  void initState() {
    super.initState();
    _initBluetooth();
    _bt.connectionStream.listen((connected) {
      setState(() {
        _connected = connected;
      });
    });

    _bt.lines.listen((line) {
      setState(() {
        _log.insert(0, line);
        if (_log.length > 200) {
          _log.removeLast();
        }

        // Try to parse Arduino JSON messages
        try {
          final msg = jsonDecode(line);
          if (msg is Map<String, dynamic>) {
            _handleJsonMessage(msg);
          }
        } catch (_) {
          // ignore non-JSON lines
        }
      });
    });
  }

  Future<void> _initBluetooth() async {
    final devices = await _bt.getBondedDevices();
    setState(() {
      _devices = devices;
      if (_devices.isNotEmpty) {
        _selectedDevice = _devices.first;
      }
    });
  }

  void _handleJsonMessage(Map<String, dynamic> msg) {
    final type = msg['type'];

    if (type == 'status') {
      // Status message from sendBTStatus
      // You could surface this separately if you want
    } else if (type == 'error') {
      // Error from sendBTError
      ScaffoldMessenger.of(context).showSnackBar(
        SnackBar(content: Text('Error: ${msg['message']}')),
      );
    } else if (type == 'weight') {
      // Weight from sendBTWeight
      final value = msg['value'];
      if (value is num) {
        _lastWeight = value.toDouble();
      }
    } else if (type == 'process') {
      // Process from sendBTProcessUpdate
      _currentProcess = msg['name']?.toString();
      _currentStage = msg['stage']?.toString();
      final p = msg['progress'];
      if (p is num) {
        _currentProgress = p.toInt();
      }
    }
  }

  Future<void> _connect() async {
    if (_selectedDevice == null) return;
    setState(() {
      _connecting = true;
    });
    try {
      await _bt.connect(_selectedDevice!);
    } catch (e) {
      if (mounted) {
        ScaffoldMessenger.of(context).showSnackBar(
          SnackBar(content: Text('Connection failed: $e')),
        );
      }
    } finally {
      if (mounted) {
        setState(() {
          _connecting = false;
        });
      }
    }
  }

  Future<void> _disconnect() async {
    await _bt.disconnect();
  }

  void _sendCommand(String cmd) {
    if (!_connected) {
      ScaffoldMessenger.of(context).showSnackBar(
        const SnackBar(content: Text('Not connected to Bluetooth')),
      );
      return;
    }
    _bt.sendLine(cmd);
  }

  @override
  void dispose() {
    _bt.dispose();
    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    final theme = Theme.of(context);
    final isDark = theme.brightness == Brightness.dark;

    return Scaffold(
      appBar: AppBar(
        title: const Text('GK Dialyzer Controller'),
        backgroundColor: Colors.blue,
        foregroundColor: Colors.white,
      ),
      body: Column(
        children: [
          // 🔵 Connection Bar
          Container(
            padding: const EdgeInsets.all(12),
            color: isDark ? Colors.blueGrey[900] : Colors.blue[50],
            child: Column(
              crossAxisAlignment: CrossAxisAlignment.start,
              children: [
                const Text(
                  'Bluetooth Device',
                  style: TextStyle(fontWeight: FontWeight.bold),
                ),
                const SizedBox(height: 8),
                Row(
                  children: [
                    Expanded(
                      child: DropdownButton<BluetoothDevice>(
                        isExpanded: true,
                        value: _selectedDevice,
                        hint: const Text('Select HC-05 Device'),
                        items: _devices
                            .map(
                              (d) => DropdownMenuItem(
                            value: d,
                            child: Text('${d.name ?? 'Unknown'} (${d.address})'),
                          ),
                        )
                            .toList(),
                        onChanged: (d) {
                          setState(() {
                            _selectedDevice = d;
                          });
                        },
                      ),
                    ),
                    const SizedBox(width: 8),
                    _connected
                        ? ElevatedButton.icon(
                      onPressed: _disconnect,
                      icon: const Icon(Icons.link_off),
                      label: const Text('Disconnect'),
                      style: ElevatedButton.styleFrom(
                        backgroundColor: Colors.red,
                        foregroundColor: Colors.white,
                      ),
                    )
                        : ElevatedButton.icon(
                      onPressed: _connecting ? null : _connect,
                      icon: _connecting
                          ? const SizedBox(
                        width: 16,
                        height: 16,
                        child: CircularProgressIndicator(strokeWidth: 2),
                      )
                          : const Icon(Icons.link),
                      label: Text(_connecting ? 'Connecting...' : 'Connect'),
                    ),
                  ],
                ),
                const SizedBox(height: 8),
                Row(
                  children: [
                    Icon(
                      _connected ? Icons.bluetooth_connected : Icons.bluetooth_disabled,
                      color: _connected ? Colors.green : Colors.red,
                    ),
                    const SizedBox(width: 8),
                    Text(
                      _connected ? 'Connected' : 'Not connected',
                      style: TextStyle(
                        color: _connected ? Colors.green[700] : Colors.red[700],
                        fontWeight: FontWeight.w600,
                      ),
                    ),
                  ],
                ),
              ],
            ),
          ),

          // 🧪 Status Panel (weight + process)
          Padding(
            padding: const EdgeInsets.all(8.0),
            child: Row(
              children: [
                Expanded(
                  child: Card(
                    child: Padding(
                      padding: const EdgeInsets.all(12),
                      child: Column(
                        crossAxisAlignment: CrossAxisAlignment.start,
                        children: [
                          const Text(
                            'Weight (g)',
                            style: TextStyle(fontWeight: FontWeight.bold),
                          ),
                          const SizedBox(height: 4),
                          Text(
                            _lastWeight?.toStringAsFixed(1) ?? '--',
                            style: theme.textTheme.headlineSmall,
                          ),
                        ],
                      ),
                    ),
                  ),
                ),
                Expanded(
                  child: Card(
                    child: Padding(
                      padding: const EdgeInsets.all(12),
                      child: Column(
                        crossAxisAlignment: CrossAxisAlignment.start,
                        children: [
                          const Text(
                            'Process',
                            style: TextStyle(fontWeight: FontWeight.bold),
                          ),
                          const SizedBox(height: 4),
                          Text(_currentProcess ?? '--'),
                          Text(_currentStage ?? ''),
                          if (_currentProgress != null)
                            Padding(
                              padding: const EdgeInsets.only(top: 4),
                              child: LinearProgressIndicator(
                                value: (_currentProgress!.clamp(0, 100)) / 100.0,
                              ),
                            ),
                        ],
                      ),
                    ),
                  ),
                ),
              ],
            ),
          ),

          // 🔘 Command Buttons
          Padding(
            padding: const EdgeInsets.symmetric(horizontal: 8.0),
            child: Wrap(
              spacing: 8,
              runSpacing: 8,
              children: [
                _commandButton('Init', Colors.indigo, () => _sendCommand('init')),
                _commandButton('Rinse', Colors.blue, () => _sendCommand('rinse')),
                _commandButton('Clean', Colors.orange, () => _sendCommand('clean')),
                _commandButton('Affusion', Colors.purple, () => _sendCommand('affusion')),
                _commandButton('TBV Test', Colors.teal, () => _sendCommand('test')),
                _commandButton('Stop', Colors.red, () => _sendCommand('stop')),
              ],
            ),
          ),

          const SizedBox(height: 8),

          // 📜 Log
          const Padding(
            padding: EdgeInsets.all(8.0),
            child: Align(
              alignment: Alignment.centerLeft,
              child: Text(
                'Arduino Messages',
                style: TextStyle(fontWeight: FontWeight.bold),
              ),
            ),
          ),
          Expanded(
            child: Container(
              color: Colors.black,
              child: ListView.builder(
                reverse: true,
                itemCount: _log.length,
                itemBuilder: (context, index) {
                  return Text(
                    _log[index],
                    style: const TextStyle(
                      color: Colors.greenAccent,
                      fontFamily: 'monospace',
                      fontSize: 12,
                    ),
                  );
                },
              ),
            ),
          ),
        ],
      ),
    );
  }

  Widget _commandButton(String label, Color color, VoidCallback onPressed) {
    return SizedBox(
      width: 110,
      child: ElevatedButton(
        onPressed: onPressed,
        style: ElevatedButton.styleFrom(
          backgroundColor: color,
          foregroundColor: Colors.white,
        ),
        child: Text(label, textAlign: TextAlign.center),
      ),
    );
  }
}
