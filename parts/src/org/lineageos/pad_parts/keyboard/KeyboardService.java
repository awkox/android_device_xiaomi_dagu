/*
 * SPDX-FileCopyrightText: The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

package org.lineageos.pad_parts.keyboard;

import android.app.Service;
import android.content.Intent;
import android.os.Handler;
import android.os.IBinder;
import android.os.Looper;
import android.util.Log;

public class KeyboardService extends Service {

    private static final String TAG = "KeyboardService";
    private static final boolean DEBUG = true;
    private static final long KEYBOARD_POLL_INTERVAL_MS = 1000;

    private final Handler mHandler = new Handler(Looper.getMainLooper());
    private Boolean mLastConnected;

    private final Runnable mKeyboardPoller = new Runnable() {
        @Override
        public void run() {
            onKeyboardConnected(KeyboardUtils.isKeyboardConnected());
            mHandler.postDelayed(this, KEYBOARD_POLL_INTERVAL_MS);
        }
    };

    @Override
    public void onCreate() {
        if (DEBUG) Log.d(TAG, "Creating service");
        super.onCreate();

        KeyboardUtils.enableKeyboard(true);

        // Apply the IME policy immediately; the poller only reports later
        // changes and would otherwise leave an already-connected keyboard
        // unnoticed until the first interval.
        onKeyboardConnected(KeyboardUtils.isKeyboardConnected());
        mHandler.post(mKeyboardPoller);
    }

    @Override
    public int onStartCommand(Intent intent, int flags, int startId) {
        if (DEBUG) Log.d(TAG, "Starting service");
        return START_STICKY;
    }

    @Override
    public void onDestroy() {
        if (DEBUG) Log.d(TAG, "Destroying service");
        super.onDestroy();

        mHandler.removeCallbacks(mKeyboardPoller);
        KeyboardUtils.enableKeyboard(false);
    }

    @Override
    public IBinder onBind(Intent intent) {
        return null;
    }

    public void onKeyboardConnected(boolean connected) {
        if (mLastConnected != null && connected == mLastConnected) {
            return;
        }
        mLastConnected = connected;
        KeyboardUtils.setShowImeWithHardKeyboard(this, !connected);
    }
}
