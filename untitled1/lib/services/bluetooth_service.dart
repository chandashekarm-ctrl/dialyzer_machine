// lib/services/bluetooth_service.dart
import 'dart:async';
import 'dart:convert';

import 'package:flutter/foundation.dart';
import 'package:flutter_bluetooth_serial/flutter_bluetooth_serial.dart';

import '../models/machine_state.dart';

class BluetoothService {
  BluetoothService._internal();
  static final BluetoothService _instance = BluetoothService._internal();
  factory BluetoothService() => _instance;

  final FlutterBluetoothSerial _bluetooth = FlutterBluetoothSerial.instance;

  BluetoothConnection? _connection;
  String _buffer = '';

  final StreamController<String> _lineController =
  StreamController<String>.broadcast();
  Stream<String> get lines => _lineController.stream;

  final StreamController<bool> _connectionController =
  StreamController<bool>.broadcast();
  Stream<bool> get connectionStream => _connectionController.stream;

  bool get isConnected =>
      _connection != null && _connection!.isConnected == true;

  /// Global machine state
  final ValueNotifier<MachineState> machineState =
  ValueNotifier<MachineState>(const MachineState());

  Future<List<BluetoothDevice>> getBondedDevices() async {
    try {
      return await _bluetooth.getBondedDevices();
    } catch (_) {
      return [];
    }
  }

  Future<void> connect(BluetoothDevice device) async {
    if (isConnected) {
      await disconnect();
    }

    _connection = await BluetoothConnection.toAddress(device.address);
    _connectionController.add(true);

    _connection!.input?.listen(_onDataReceived).onDone(() {
      _connection = null;
      _connectionController.add(false);
    });
  }

  Future<void> disconnect() async {
    if (_connection != null) {
      await _connection!.close();
      _connection = null;
      _connectionController.add(false);
    }
  }

  void sendLine(String line) {
    if (!isConnected) return;
    final bytes = utf8.encode('$line\n');
    _connection!.output.add(Uint8List.fromList(bytes));
    _connection!.output.allSent;
  }

  void _onDataReceived(Uint8List data) {
    _buffer += ascii.decode(data);

    int index;
    while ((index = _buffer.indexOf('\n')) != -1) {
      final line = _buffer.substring(0, index).trim();
      _buffer = _buffer.substring(index + 1);
      if (line.isNotEmpty) {
        _lineController.add(line);
        _parseJsonIfAny(line);
      }
    }
  }

  void _parseJsonIfAny(String line) {
    try {
      final decoded = jsonDecode(line);
      if (decoded is! Map<String, dynamic>) return;

      final type = decoded['type']?.toString();

      if (type == 'status') {
        final msg = decoded['message']?.toString();
        machineState.value =
            machineState.value.copyWith(lastStatus: msg, lastError: null);
      } else if (type == 'error') {
        final msg = decoded['message']?.toString();
        machineState.value = machineState.value.copyWith(lastError: msg);
      } else if (type == 'weight') {
        final value = decoded['value'];
        if (value is num) {
          machineState.value =
              machineState.value.copyWith(weight: value.toDouble());
        }
      } else if (type == 'process') {
        final name = decoded['name']?.toString();
        final stage = decoded['stage']?.toString();
        final pVal = decoded['progress'];
        int? progress;
        if (pVal is num) progress = pVal.toInt();

        machineState.value = machineState.value.copyWith(
          processName: name,
          stage: stage,
          progress: progress,
        );
      } else if (type == 'sensors') {
        // Optional: if Arduino sends PS1/PS2 as sensors
        final ps1 = decoded['ps1'];
        final ps2 = decoded['ps2'];
        machineState.value = machineState.value.copyWith(
          ps1: ps1 is num ? ps1.toDouble() : machineState.value.ps1,
          ps2: ps2 is num ? ps2.toDouble() : machineState.value.ps2,
        );
      }
    } catch (_) {
      // Not JSON, ignore
    }
  }

  void dispose() {
    _lineController.close();
    _connectionController.close();
  }
}
