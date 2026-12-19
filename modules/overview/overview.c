#ifndef OVERVIEW_MAX_ZOOM
#define OVERVIEW_MAX_ZOOM 0.5
#endif

#ifndef OVERVIEW_MIN_ZOOM
#define OVERVIEW_MIN_ZOOM 0.1
#endif

#ifndef OVERVIEW_PADDING
#define OVERVIEW_PADDING 32
#endif

#ifndef OVERVIEW_NEAREST
#define OVERVIEW_NEAREST 5
#endif

#ifndef OVERVIEW_DRAG_THRESHOLD
#define OVERVIEW_DRAG_THRESHOLD 3
#endif

static int overview_on = 0;
static double overview_zoom = 1.0;
/* Mapping used for hit-testing, matching the transform in picom:
 * screen = overview_target + (world - overview_box_center) * overview_zoom */
static double overview_box_cx = 0.0, overview_box_cy = 0.0;
static double overview_target_x = 0.0, overview_target_y = 0.0;
static Window overview_saved_sel = None;

static int
overview_is_active(void)
{
	return overview_on;
}

static int
overview_round(double value)
{
	return (int)(value >= 0.0 ? value + 0.5 : value - 0.5);
}

static long
overview_q8(double value)
{
	double q = value * 256.0;
	if (q > 2147483647.0)
		q = 2147483647.0;
	if (q < -2147483648.0)
		q = -2147483648.0;
	return (long)(int32_t)(q >= 0.0 ? q + 0.5 : q - 0.5);
}

static void
overview_send_transform(double zoom, double cam_x, double cam_y)
{
	static Atom atom = None;
	long vals[3];

	if (!atom)
		atom = XInternAtom(dpy, "_VXWM_OVERVIEW", False);
	vals[0] = overview_q8(zoom);
	vals[1] = overview_q8(cam_x);
	vals[2] = overview_q8(cam_y);
	XChangeProperty(dpy, root, atom, XA_CARDINAL, 32, PropModeReplace,
	                (unsigned char *)vals, 3);
	XFlush(dpy);
}

static int
overview_picom_ready(void)
{
	static Atom ready_atom = None;
	Atom actual;
	int format;
	unsigned long n, left;
	unsigned char *data = NULL;
	int ok = 0;

	if (!ready_atom)
		ready_atom = XInternAtom(dpy, "_VXWM_OVERVIEW_READY", False);
	if (XGetWindowProperty(dpy, root, ready_atom, 0, 1, False, XA_CARDINAL,
	                       &actual, &format, &n, &left, &data) == Success) {
		ok = (data != NULL && format == 32 && n >= 1);
		if (data)
			XFree(data);
	}
	return ok;
}

/* Pick the focused window plus up to OVERVIEW_NEAREST-1 nearest visible windows,
 * trying to keep the whole group inside the work area at OVERVIEW_MIN_ZOOM. */
static int
overview_compute_cluster(Monitor *m, Client *anchor, double *out_z,
                         double *out_box_cx, double *out_box_cy,
                         double *out_target_x, double *out_target_y)
{
	Client *c, **cand;
	int n = 0, cn = 0, i, total, used_count = 0;
	char *used;
	double acx = anchor->x + WIDTH(anchor) / 2.0;
	double acy = anchor->y + HEIGHT(anchor) / 2.0;
	double x0 = anchor->x, y0 = anchor->y;
	double x1 = anchor->x + WIDTH(anchor), y1 = anchor->y + HEIGHT(anchor);
	double fit_w = (double)m->ww - 2.0 * OVERVIEW_PADDING;
	double fit_h = (double)m->wh - 2.0 * OVERVIEW_PADDING;
	double raw_fit, z, box_cx, box_cy, tx, ty;

	for (c = m->clients; c; c = c->next)
		if (ISVISIBLE(c))
			n++;
	if (n <= 0)
		return 0;
	cand = ecalloc(n, sizeof(Client *));
	used = ecalloc(n, 1);
	for (c = m->clients; c; c = c->next) {
		if (ISVISIBLE(c) && c != anchor)
			cand[cn++] = c;
	}
	if (fit_w < 1.0)
		fit_w = m->ww;
	if (fit_h < 1.0)
		fit_h = m->wh;

	total = OVERVIEW_NEAREST;
	if (total < 1)
		total = 1;
	used_count = 1; /* anchor */
	while (used_count < total && used_count < n) {
		int best = -1;
		double best_d = 0.0;
		for (i = 0; i < cn; i++) {
			double dx, dy, d;
			if (used[i])
				continue;
			dx = (cand[i]->x + WIDTH(cand[i]) / 2.0) - acx;
			dy = (cand[i]->y + HEIGHT(cand[i]) / 2.0) - acy;
			d = dx * dx + dy * dy;
			if (best < 0 || d < best_d) {
				best = i;
				best_d = d;
			}
		}
		if (best < 0)
			break;
		{
			double nx0 = x0 < cand[best]->x ? x0 : cand[best]->x;
			double ny0 = y0 < cand[best]->y ? y0 : cand[best]->y;
			double nx1 = x1 > cand[best]->x + WIDTH(cand[best]) ?
			                 x1 : cand[best]->x + WIDTH(cand[best]);
			double ny1 = y1 > cand[best]->y + HEIGHT(cand[best]) ?
			                 y1 : cand[best]->y + HEIGHT(cand[best]);
			double bw = nx1 - nx0, bh = ny1 - ny0;
			double f;
			if (bw < 1.0)
				bw = 1.0;
			if (bh < 1.0)
				bh = 1.0;
			f = fit_w / bw;
			if (fit_h / bh < f)
				f = fit_h / bh;
			if (f < OVERVIEW_MIN_ZOOM) {
				used[best] = 1;
				used_count++;
				break; /* farther windows will only make it worse */
			}
			x0 = nx0;
			y0 = ny0;
			x1 = nx1;
			y1 = ny1;
		}
		used[best] = 1;
		used_count++;
	}
	free(cand);
	free(used);

	{
		double bw = x1 - x0, bh = y1 - y0;
		if (bw < 1.0)
			bw = 1.0;
		if (bh < 1.0)
			bh = 1.0;
		raw_fit = fit_w / bw;
		if (fit_h / bh < raw_fit)
			raw_fit = fit_h / bh;
	}
	z = raw_fit > OVERVIEW_MAX_ZOOM ? OVERVIEW_MAX_ZOOM : raw_fit;
	if (z < OVERVIEW_MIN_ZOOM)
		z = OVERVIEW_MIN_ZOOM;
	box_cx = (x0 + x1) / 2.0;
	box_cy = (y0 + y1) / 2.0;
	tx = m->wx + m->ww / 2.0;
	ty = m->wy + m->wh / 2.0;
	*out_z = z;
	*out_box_cx = box_cx;
	*out_box_cy = box_cy;
	*out_target_x = tx;
	*out_target_y = ty;
	return 1;
}

static void
overview_enter(void)
{
	Monitor *m = selmon;
	Client *anchor;
	double z, box_cx, box_cy, tx, ty, cam_x, cam_y;

	if (!m || overview_on)
		return;
	/* shortcut: transform is around the single root center; per-monitor overview needs picom changes */
	if (m->next || (mons && mons->next))
		return;
	anchor = m->sel;
	if (!anchor || !ISVISIBLE(anchor))
		return;
	if (!overview_picom_ready())
		return;
	if (!overview_compute_cluster(m, anchor, &z, &box_cx, &box_cy, &tx, &ty))
		return;

	cam_x = box_cx - (tx - sw / 2.0) / z;
	cam_y = box_cy - (ty - sh / 2.0) / z;
	if (XGrabKeyboard(dpy, root, False, GrabModeAsync, GrabModeAsync,
	                  CurrentTime) != GrabSuccess)
		return;
	if (XGrabPointer(dpy, root, False,
	                 ButtonPressMask|ButtonReleaseMask|PointerMotionMask,
	                 GrabModeAsync, GrabModeAsync, None,
	                 cursor[CurNormal]->cursor, CurrentTime) != GrabSuccess) {
		XUngrabKeyboard(dpy, CurrentTime);
		return;
	}
	overview_zoom = z;
	overview_box_cx = box_cx;
	overview_box_cy = box_cy;
	overview_target_x = tx;
	overview_target_y = ty;
	overview_saved_sel = anchor->win;
	overview_on = 1;
	overview_send_transform(z, cam_x, cam_y);
}

static void
overview_deactivate(int restore_focus)
{
	if (!overview_on)
		return;
	overview_on = 0;
	XUngrabKeyboard(dpy, CurrentTime);
	XUngrabPointer(dpy, CurrentTime);
	overview_send_transform(1.0, sw / 2.0, sh / 2.0);
	if (restore_focus && overview_saved_sel) {
		Client *c = wintoclient(overview_saved_sel);
		if (c && ISVISIBLE(c))
			focus(c);
	}
	overview_saved_sel = None;
}

static void
overview_abort(void)
{
	overview_deactivate(0);
}

static void
overview_select(Client *c)
{
	Monitor *m;

	overview_deactivate(0);
	if (!c || !ISVISIBLE(c))
		return;
	m = c->mon;
	focus(c);
#if INFINITE_TAGS
	if (m && m->lt[m->sellt]->arrange == NULL && !c->is_pinned) {
		Arg a = {.v = c};
		centerwindow(&a);
	}
#endif
	if (m)
		restack(m);
}

static void
overview_cycle(int dir)
{
	Client *c = NULL, *i;
	Monitor *m = selmon;

	if (!m->sel)
		return;
	if (dir > 0) {
		for (c = m->sel->next; c && !ISVISIBLE(c); c = c->next);
		if (!c)
			for (c = m->clients; c && !ISVISIBLE(c); c = c->next);
	} else {
		for (i = m->clients; i != m->sel; i = i->next)
			if (ISVISIBLE(i))
				c = i;
		if (!c)
			for (; i; i = i->next)
				if (ISVISIBLE(i))
					c = i;
	}
	if (c && c != m->sel)
		focus(c);
}

static Client *
overview_client_at(int px, int py)
{
	Monitor *m = selmon;
	double z = overview_zoom;
	Client *c;

	if (m->showbar && py >= m->by && py < m->by + bh
	&& px >= m->wx && px < m->wx + m->ww)
		return NULL;
	for (c = m->stack; c; c = c->snext) {
		double x0, y0, x1, y1;

		if (!ISVISIBLE(c))
			continue;
		x0 = overview_target_x + (c->x - overview_box_cx) * z;
		y0 = overview_target_y + (c->y - overview_box_cy) * z;
		x1 = overview_target_x + (c->x + WIDTH(c) - overview_box_cx) * z;
		y1 = overview_target_y + (c->y + HEIGHT(c) - overview_box_cy) * z;
		if (px >= x0 && px < x1 && py >= y0 && py < y1)
			return c;
	}
	return NULL;
}

static void
toggleoverview(const Arg *arg)
{
	(void)arg;
	if (overview_on)
		overview_deactivate(1);
	else
		overview_enter();
}

static int
overview_keypress(XKeyEvent *ev)
{
	unsigned int i, state = CLEANMASK(ev->state);
	KeySym keysym = XKeycodeToKeysym(dpy, (KeyCode)ev->keycode, 0);

	if (state == 0) {
		switch (keysym) {
		case XK_Escape:
			overview_deactivate(1);
			return 1;
		case XK_Return:
		case XK_KP_Enter:
			if (selmon->sel && ISVISIBLE(selmon->sel))
				overview_select(selmon->sel);
			else
				overview_deactivate(1);
			return 1;
		case XK_Left:
		case XK_Up:
		case XK_h:
		case XK_k:
			overview_cycle(-1);
			return 1;
		case XK_Right:
		case XK_Down:
		case XK_l:
		case XK_j:
			overview_cycle(1);
			return 1;
		default:
			break;
		}
	}
	for (i = 0; i < LENGTH(keys); i++) {
		if (keysym == keys[i].keysym
		&& CLEANMASK(keys[i].mod) == state
		&& keys[i].func) {
			if (keys[i].func == toggleoverview) {
				keys[i].func(&keys[i].arg);
				return 1;
			}
			overview_deactivate(1);
			return 0; /* let the bound action run normally */
		}
	}
	return 1; /* swallow unbound keys while overview is modal */
}

static void
overview_drag_client(Client *c, XButtonEvent *start)
{
	XEvent ev;
	int moved = 0;
	int start_x = start->x_root, start_y = start->y_root;
	double c0x = c->x, c0y = c->y;
	double z = overview_zoom > 0.0 ? overview_zoom : 1.0;
	Monitor *m = c->mon;

	for (;;) {
		XMaskEvent(dpy, ButtonReleaseMask|PointerMotionMask|ExposureMask, &ev);
		if (ev.type == MotionNotify) {
			int dx = ev.xmotion.x_root - start_x;
			int dy = ev.xmotion.y_root - start_y;
			int nx, ny;

			if (!moved && abs(dx) < OVERVIEW_DRAG_THRESHOLD &&
			    abs(dy) < OVERVIEW_DRAG_THRESHOLD)
				continue;
			if (!moved) {
				moved = 1;
				focus(c);
				if (m)
					restack(m);
			}
			nx = overview_round(c0x + dx / z);
			ny = overview_round(c0y + dy / z);
			if (nx != c->x || ny != c->y) {
				c->x = nx;
				c->y = ny;
				XMoveWindow(dpy, c->win, c->x, c->y);
				XSync(dpy, False);
			}
		} else if (ev.type == ButtonRelease) {
			break;
		} else if (ev.type == Expose || ev.type == ConfigureRequest ||
		           ev.type == MapRequest) {
			handler[ev.type](&ev);
		}
	}
	if (!moved) {
		overview_select(c);
		return;
	}
#if ENHANCED_TOGGLE_FLOATING && RESTORE_SIZE_AND_POS_ETF
	c->wasmanuallyedited = 1;
	if (c->isfloating) {
		c->sfx = c->x;
		c->sfy = c->y;
		c->sfw = c->w;
		c->sfh = c->h;
	}
#endif
	if (m)
		drawbar(m);
}

static int
overview_buttonpress(XButtonEvent *ev)
{
	Client *c;

	if (ev->button == Button3) {
		overview_deactivate(1);
		return 1;
	}
	if (ev->button != Button1)
		return 1;
	c = overview_client_at(ev->x_root, ev->y_root);
	if (!c) {
		overview_deactivate(1);
		return 1;
	}
	if (selmon->lt[selmon->sellt]->arrange == NULL && !c->is_pinned)
		overview_drag_client(c, ev);
	else
		overview_select(c);
	return 1;
}
