package com.minios

import android.app.Activity
import android.os.Bundle
import android.view.Surface
import android.view.SurfaceHolder
import android.view.SurfaceView

class MainActivity : Activity(), SurfaceHolder.Callback {
companion object {
init { System.loadLibrary("minios") }
}
external fun nativeStart(surface: Surface)
external fun nativeStop()
external fun nativeTouch(x: Float, y: Float, action: Int)

override fun onCreate(savedInstanceState: Bundle?) {
super.onCreate(savedInstanceState)
val sv = SurfaceView(this)
sv.holder.addCallback(this)
sv.setOnTouchListener { _, e ->
nativeTouch(e.x, e.y, e.actionMasked)
true
}
setContentView(sv)
}
override fun surfaceCreated(h: SurfaceHolder) { nativeStart(h.surface) }
override fun surfaceChanged(h: SurfaceHolder, f: Int, w: Int, hh: Int) {}
override fun surfaceDestroyed(h: SurfaceHolder) { nativeStop() }
}
