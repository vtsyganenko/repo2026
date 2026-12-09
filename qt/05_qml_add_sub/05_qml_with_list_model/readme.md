### Implementation with QAbstractListModel.

In this example we implement `HistoryModel` inherited from `QAbstractListModel`.

- define roles
- implement the required methods (`rowCount`, `data`, `roleNames`)
- register the model in QML
- use it in the `ListView`

Here we register model in QML:
```cpp
qmlRegisterType<HistoryModel>("Backend.History", 1, 0, "History");
```

Here we instantiate the model and use it alongside with Logger:
```qml
    import Backend.History 1.0

    <...>

    // signal also could be caught in the Calculator above
    Connections {
        target: calc
        // Qt 5.15
        function onExpressionEvaluated(expression) {
            console.log(expression)
            Logger.log(expression)
            historyModel.addItem(expression)
        }
    }

    History {
        id: historyModel
    }
```

Here is how we use model in the `ListView`:
```qml
    ListView {
        id: listView
        Layout.fillWidth: true
        Layout.fillHeight: true
        clip: true
        model: historyModel
        delegate: Text {
            text: "[" + model.timestamp + "] " + model.expression
        }
        onCountChanged: positionViewAtEnd()
    }
```
