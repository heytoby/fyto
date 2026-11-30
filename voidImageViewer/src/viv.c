//
// Copyright 2025 voidtools / David Carpenter
// 
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
// 
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
// 
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.
//
// VoidImageViewer

// TODO:
// add UI option for config_title_bar_format.
// compile on mingw
// review jump-to focus
// option to show full path like MPC
// Undo option, after delete, undo the delete and re-add the image to the playlist.
// delete crashes on win9x, might indicate a deeper issue..
// fix horrible screen buffer mangling by Windows when resizing the window or auto fitting the window.
// msi installer
// ARM/ARM64 installer
// install for current user only option, install to %LocalAppData%\Programs
// dark mode (nothing in viv has Microsoft dark theme support -I will have to render ALL controls myself)
// Use Direct3D to render images when shrinking.
// use sort order from Windows Explorer folder.
// Copy the zoomed part of the image to another buffer and stretch that to avoid gdi driver issues when zooming in really close with large images.
// - get image width/length via IPC
// - get/set viv display area width/length via IPC
// Support piping of image data for ImageMagic support
// - set/get zoom level 
// - change zoom in/out level in 1/10/100 percent steps
// - auto zoom levels: always fit to width, always fit to height, zoom inside (fit to width or height so that still the whole image is shown), zoom outside (fit to width or height so that the window is fully filled)
// - option to keep the custom zoom level while image displayed changed
// - by holding left mouse button on displayed image and moving the mouse, move viv window when using "zoom inside" mode, else move image inside viv window
// - keyboard shortcut Ctrl+C to copy viv display area to clipboard and Ctrl+V to paste the image from clipboard and display it.
// - I use ImageMagick's convert.exe and GraphicsMagick's gm.exe tools for color correction an image sharpening. I need to pipe out the image showing in viv to those apps and pipe in the output of those apps to viv and display the processed image without writing to disk, i.e. viv write to STOUT and read from STDIN.
// - may be there could be an option in viv that the user just provide the executable names and the command line parameters that optionally would be executed whenever the file displayed changes. - some sort of multiple instances setting, eg: viv.exe -no-new-instance -other command line arguments... -could also support named instances
// - set/get file name of displayed image. Considering when clipboard/STDIN is displayed, it would be nice to still be able to get the name of the file that was displayed before showing the clipboard/STDIN.
// - auto update the image displayed when the image on disk (or the clipboard) has changed
// - next/previous image with option to show files in subfolders. Considering when clipboard/STDIN is displayed, the base image would be the file that was displayed before showing the clipboard/STDIN.
// - border less window with retractable title bar
// - dark skin (use system theme)
// - snap viv window to other windows and the monitor borders
// - no minimum viv window size restriction
// - open/edit image with another app
// - color correction, white balance, sharpening
// - == mehdi
// create a playlist file format (aka an album of images)
// Ken Burns Effect Slideshows with FFMPeg -stamimail -https://el-tramo.be/blog/ken-burns-ffmpeg/
// open a file with the filename clipboard: to open the clipboard
// open a file with the filename stdin: to open stdin
// Check we are using ICC
// show main window on monitor that the cursor is currently on, like MPC-HC.
// remove GetFileAttributesEx or replace with GetFileAttributes..
// Ctrl + V to paste image from the clipboard into voidImageViewer??
// a touch window from inside option
// add support for APNG
// A Play All Instances option that plays/pause all instances
// keyboard shortcut to toggle Everything randomize.
// middle mouse action, scroll and control slideshow speed
// make VIV more aware of other VIV windows for improved tile support.. cascade etc..
// OpenGL renderer
// Direct3D renderer
// graphics::GetHalftonePalette for 256 color mode.
// high dpi icons
// control toolbar customization
// install bmp/jpg only if the default value for HKEY_CLASSES_ROOT\.bmp is bmpfile or voidImageViewer.bmpfile -don't replace non default ones. default hard to determine for each version of Windows -avoiding for now.
// string table for localization.
// right click -> open with ...open with, or rather get a proper context menu. CDefFolderMenu_Create2
// keep window aspect size option
// generate a shuffle list of indexes for the Everything randomize option.
// image playlists. m3u? efu? -command line option to load a list of filenames from a txt/efu file lists.
// shift + Ctrl + Numpad arrow keys for faster/slower movement
// when panning the image, clamp to the image edge, instead of the image center.
// paste dib from clipboard CF_DIB
// therube: Just to note...  Something like: voidImageViewer.exe "\my documents" or voidImageViewer.exe "\my documents\"  , will load "images" found in the \my documents\ directory.  Though somethig like: fyto.exe "\my documents\*" or fyto.exe "\my documents\*.*"  will load (I suppose it is) ALL images on your computer. fyto.exe "\my documents\*.jpg" works as expected. 
// maintain correct image aspect ratio when window is clipped on auto size.
// if we have a small image 64x64 and zoom right in, the image still fits inside our window -if we then go fullscreen the image is massive, we should check if Fill Window is triggered and disable the zoom in fullscreen mode.
//
// DONE:
// *deleting the last image in a playlist does not clear the image.
// *added xbutton action
// *dont invalidate when zooming out when we are already zoomed out the most.
// *when keep aspect ratio is off, zooming in should use the bad aspect otherwise aspect gradually changes to same aspect.
// *added ctrl mousewheel action
// *fixed an issue when only one image was in the playlist.
// *fixed a leak when loading an image.
// *fixed a crash when there was only one shuffled image.
// *improved randomize seeding
// *fixed a leak when loading an image while already loading an image.
// *rotate option -using verbs
// *added /x /y /width /height /minimal /compact command line options.
// *fixed /dc command line option
// *j - jump to list - replaces navigate menu.
// *everything search
// *added f2 rename.
// *current image is added to playlist when adding an image to the playlist and the playlist is empty.
// *fix stream for gifs, don't load the entire image before loading the gif. _viv_istream_t hurts loading performance, will leave CreateStreamOnHGlobal for now.
// *allow WM_CLOSE from admin/nonadmin. 
// *sysmenu when fullscreen -needed to show size cursors
// *fixed a bug with move to/copy to
// *fixed a bug with save as filters.
// *fix ico association. -whats wrong with ico association?
// *startmenu shortcuts
// *dont use current directory so we can delete the folder of the current shown image .
// *select background window color
// *Important features I needed while testing:
// *I encountered sometimes Errors when I did Ctrl+Z for Undo. I think the image file indeed was moved back but for some reason it says error. Anyway, I did not notice exactly when it occurs. -no undo api, can be undone from Windows Explorer
// *Win + Arrows - shouldn't navigate, but just resize the window. -no longer navigate, not sure about resizing, need a keyboard with windows keys..
// *Ctrl+C Ctrl+X = Copy/Move the current displayed image file (for copying/moving to other location in Explorer, for cases you need to do it just once)
// *Ctrl+V = Add images to ImagePool (Instead of dropping, you can do Crtl+C in Explorer and then Ctrl+V in PhotoSIft)
// *Open Location of file (Show in Explorer).
// *Clear ΓÇô This command needs a Hotkey (Maybe Crtl+W like in Word), and Dialog Box to approve. -added as close ctrl + W
// *Write the Dimensions (weight height) of each pic and the speed of animation.
// *Voidimageviewer has a nice feature of controlling the animation rate (speed), to make it fast/slower.
// *open clipboard to view image in clipboard? -no must be file based for now
// *Mousewheel up/down ΓÇô Most of image viewers use these keys for one of two actions: 1. Next image / Previous image 2. Zoom in / Zoom out -keyboard shortcut to toggle between the two.
// *print -using preview to print ..
// *play gifs atleast once.
// *separate setting for filter quality when fullscreen/windowed. -why?
// *set as desktop background
// *SetThreadExecutionState (prevent sleep) - SC_MONITORPOWER and SC_SCREENSAVE work.
// *custom slideshow rate
// *status bar to show rate changes and other information.
// *animation menu
// *portable with ini options.
// *copy to / move to menu
// *open location AND select current filename.
// *use a nice stretch when displaying the image for the first time? -always use a nice stretch.
// *alt + 1, alt + 2, alt + 3, alt + 4 window sizes
// *pressing left / right should stop slideshow? -nope
// *f11 shouldn't be a toggle.
// *when fill window is selected and then 1:1 is selected, selecting 1:1 again, should go back to fill window. 1:1 to is more of a action, and the tick is to indicate that it is currently 1:1, it should not be treated as a switch
// *animation control pause/advance frame
// *draw alpha blending images correctly (snail_test.gif)
// *mouse back forward button support
// *check current item in playlist
// *tick 1:1 in view menu when 1:1
// *COLORONCOLOR or HALFTONE mode.
// *file associations
// *multiple instances / single instance.
// *open folders (from drag drop)
// *right click -> Open file location
// *rotate? -no, this is not a photo viewer and we dont modify images.
// *file -> Properties
// *show hand when image is movable? -need custom cursor.
// *middle mouse button move.
// *gamma control -we assume monitor is set correctly and that images do not need modifying.
// *file -> print / page setup
// *really goto the next image after deleting an image.
// *use new image (IStream) instead of a file, that way we can close the file, no longer will we keep an open handle to the file.
// *nav -> list of files
// *hide cursor on fullscreen
// *why does webp use soo much RAM when gif doesn't use any? -because we used a memory bitmap instead of a compatible bitmap -images now stored in video RAM.
// *mipmaps for shrink resizing.. could generate mipmaps on load or as needed. -too slow. maybe do this on resize only. -find a way to do this efficiently
// *add right click Exit
// *Ctrl + Shift + C = Copy filename / *add an option to copy image path ctrl + shift +c
// *Copy "Image" context menu item. -users don't want to copy the file, they want the image. -they don't want to copy meta data. -we were copying the image too with copy, but we now have a separate option to copy just the image.
// 1.0.0.11
// *rotate now rotates mipmaps correctly.
// *view -> Menu setting not remembered. -added caption and thickframe too.
// *exit in right click menu
// *rate up/down was upside down
// *option to keep last viewed image in cache.
// *when going back (left arrow key), start preloading the previous item instead.
// *F5 = reload current image.
// *fixed a crash when interrupting the loading of a multi-frame image.
// *dragging the status bar should move the window.
// *fix going fullscreen and using the window zoom, if zoomed in and we go fullscreen the zoom is too much (try a small image to see)
// *opening a non existing filename should show an error message: "File Not Found". eg: viv.exe "c:\non-existing-folder\foo.jpg" -also added "failed to load image" message for bad images.
// *hide mouse on hover.
// *using wrong registry key in _viv_install_association_by_extension.
// *vs2005 and vs2019 solutions in separate dirs.
// *remove crt.c and other unused c files.
// 1.0.0.12
// *fixed a gdi leak when freeing mipmaps
// *fixed a gdi leak when refreshing.
// *fixed changing sort loading the wrong next image.
// *added natural sort
// 1.0.0.13
// *add left click action: move window
// *large images lose center on resize. -typo in (high - rw)
// *I will add an option to auto resize the window to show the full image (50%/100%/200%) when a new image is shown. -already had option -added GUI option and improve autofit
// *break the redraw region down into rects and only stretch what we need to. -SelectClipRgn works well when using halftone.
// *back/forward mouse buttons dont work on toolbars
// *does viv update correct when we drop a folder on viv and then delete an image from that folder? does undelete show the file? -removed preload check so we always load the next image from disk, in case preload is stale. -dropping a folder creates a playlist, we will not monitor folders and we already delete from the playlist when deleting from viv.
// *don't bother preloading if the next image is the last image.
// 1.0.0.14
// *break POS and RGB into separate parts
// *allow xbuttons to repeat -noone does this.
// *move window action: I will trial scrolling if zoomed, then fallback to move window.
// *orientation metadata for rotation.
// *pixel info doesn't work if shrinking. -we incorrectly get the pixel from the mipmap.
// *webp alpha using wrong background color 
// *re-enabled WEBP_MSC_SSE41 
// *-switches -don't just use /switch, allow -switch command line options.
// *fixed rotating the wrong way.
// *correct tracking of center pixel when zooming/resizing.
// *when going full screen, check if the image is currently smaller than it would be full screen, if it is, set a flag to restore the zoom, save the zoom and set the zoom to 0.
// *D:\Misc\Game Data\Aladdin\Aladdin-RugRide.png doesn't render correctly on some zooms 85129x224 -converted int to __int64
// *check the viv icon is being used for webp. -it does, but you have to open a webp file first and allow voidimageviewer to open.
// *prevent screen saver on slideshow
// 1.0.0.15
// *fixed _viv_dst_pos_x/_viv_dst_pos_y (doubled offsets to match mpchc)
// *zooming in AND numpad+6 zooming breaks for largish images. (black bars on scrolling) -pan and zoom was overflowing, set stitch size to 512 to fix.
// In "1:1" mode, use shortcut keys to move a big picture(larger than the screen resolution), it will stop halfway. Perhaps it has something to do with the movement of the small images? -mpc does the whole image.

#define _VIV_WM_REPLY							(WM_USER+1)
#define _VIV_WM_RETRY_RANDOM_EVERYTHING_SEARCH	(WM_USER+2)

#define _VIV_ASSOCIATION_BMP				0x00000001
#define _VIV_ASSOCIATION_GIF				0x00000002
#define _VIV_ASSOCIATION_ICO				0x00000004
#define _VIV_ASSOCIATION_JPEG				0x00000008
#define _VIV_ASSOCIATION_JPG				0x00000010
#define _VIV_ASSOCIATION_PNG				0x00000020
#define _VIV_ASSOCIATION_TIF				0x00000040
#define _VIV_ASSOCIATION_TIFF				0x00000080
#define _VIV_ASSOCIATION_WEBP				0x00000100

#define _VIV_ZOOM_MAX 16

#define BCM_SETSHIELD	0x0000160C

#ifdef VERSION_X64
	#define VERSION_TARGET_MACHINE "(x64)"
#else
	#ifdef VERSION_ARM
		#define VERSION_TARGET_MACHINE "(ARM)"
	#else
		#ifdef VERSION_ARM64
			#define VERSION_TARGET_MACHINE "(ARM64)"
		#else
			#define VERSION_TARGET_MACHINE "(x86)"
		#endif
	#endif
#endif

#define _VIV_DEFAULT_SHUFFLE_ALLOCATED		(65536 / sizeof(_viv_playlist_t *))

#define VIV_YEAR_STRING2(x)	#x
#define VIV_YEAR_STRING(x)	VIV_YEAR_STRING2(x)	

// _VIV_STRETCH_BLT_STITCH_SIZE * 3.1 (pan+zoom) * 16 (zoom) MUST BE < 32768
#define _VIV_STRETCH_BLT_STITCH_SIZE		512

#include "viv.h"
#include "cold_trace.h"
#include <dwmapi.h>
static COLORREF _viv_exif_background(void);
#include "fast_jpeg.h"
#include "bitmap_orientation.h"
#include "jpeg_stream.h"
#include "file_stream.h"
#if defined(_M_X64) || defined(__x86_64__)
#include <emmintrin.h>
#endif
#include "fast_png.h"
#include "image_fit.h"
#include "l10n.h"
#include "exif.h"
#include "ui_theme.h"

enum
{
	_VIV_COPYDATA_COMMAND_LINE,
	_VIV_COPYDATA_OPEN_EVERYTHING_SEARCH,
	_VIV_COPYDATA_ADD_EVERYTHING_SEARCH,
	_VIV_COPYDATA_RANDOM_EVERYTHING_SEARCH,
};

enum
{
	_VIV_DOING_NOTHING,
	_VIV_DOING_SCROLL,
	_VIV_DOING_MSCROLL,
	_VIV_DOING_1TO1SCROLL,
};

enum
{
	_VIV_REPLY_LOAD_IMAGE_COMPLETE = 0,
	_VIV_REPLY_LOAD_IMAGE_FAILED,
	_VIV_REPLY_LOAD_IMAGE_FIRST_FRAME,
	_VIV_REPLY_LOAD_IMAGE_PREVIEW,
	_VIV_REPLY_LOAD_IMAGE_ADDITIONAL_FRAME,
};

enum
{
	_VIV_MENU_ROOT=0,
	_VIV_MENU_FILE,
	_VIV_MENU_EDIT,
	_VIV_MENU_VIEW,
	_VIV_MENU_VIEW_PRESET,
	_VIV_MENU_VIEW_WINDOW_SIZE,
	_VIV_MENU_VIEW_PANSCAN,
	_VIV_MENU_VIEW_ZOOM,
	_VIV_MENU_VIEW_ONTOP,
	_VIV_MENU_SLIDESHOW,
	_VIV_MENU_SLIDESHOW_RATE,
	_VIV_MENU_ANIMATION,
	_VIV_MENU_NAVIGATE,
	_VIV_MENU_NAVIGATE_SORT,
	_VIV_MENU_NAVIGATE_PLAYLIST,
	_VIV_MENU_HELP,
	_VIV_MENU_COUNT,
};

#define _VIV_HIDE_CURSOR_DELAY		2000

// a file descriptor or find data
// to describe the image.
/*
typedef struct _viv_fd_s
{
	unsigned __int64 id; // unique playlist id.
	unsigned __int64 date_modified; 
	unsigned __int64 size;
	unsigned __int64 date_created;
	
	// filename follows.
	// utf8_t filename[...];
	
}_viv_fd_t;
*/
// Geometry used to decide how big the window will paint an image. Captured on
// the UI thread when a prefetch starts, then used by the decode thread, so the
// two agree on the target size.
typedef struct _viv_display_env_s
{
    BOOL auto_fit;              // the window will be refitted for this image
    int area_wide, area_high;   // monitor work area (auto_fit) or viewport
    int edge;                   // requested long edge (auto_fit)
    int chrome_high;
    BOOL show_exif;
    int sidebar_limit;
    BOOL fill_window, keep_aspect, allow_shrink;
} _viv_display_env_t;

typedef struct _viv_load_job_s
{
    HANDLE thread;
    wchar_t *filename;
    int render_wide, render_high;
    BOOL use_icm, use_orientation;
    BOOL prefetch, have_preview, preview_only;
    /* Display-size prefetch: render the bitmap at exactly the size the window
       will paint, instead of decoding a full-resolution frame. The geometry is
       copied from the window when the job is created, so the decode thread
       never reads UI state. */
    BOOL display_prefetch;
    _viv_display_env_t fit_env;
    UINT64 prefetch_pixels;
    volatile LONG stop, promoted;
    BOOL prefetch_skipped;
} _viv_load_job_t;

enum { _VIV_LOAD_KEEP_FIRST = 1, _VIV_LOAD_DISCARD };

// a reply from an image load thread

typedef struct _viv_reply_s
{
	struct _viv_reply_s *next;
    _viv_load_job_t *job;
	DWORD type;
	DWORD size;
	// data follows
	
}_viv_reply_t;

// a mipmap level
typedef struct _viv_mip_s
{
//	int wide;
//	int high;
	HBITMAP hbitmap;
	struct _viv_mip_s *mipmap;
	
}_viv_mipmap_t;

// a frame in the image.
// there might be more than one.

typedef struct _viv_frame_s
{
	HBITMAP hbitmap;
	
	// next mipmap level.
	// NULL if not computed.
	_viv_mipmap_t *mipmap;
	
	// frame delay in milliseconds.
	DWORD delay;
    BOOL top_down;
	
}_viv_frame_t;

typedef struct _viv_reply_load_image_first_frame_s
{
	UINT wide;
	UINT high;
	UINT frame_count;
	_viv_frame_t frame;
	
}_viv_reply_load_image_first_frame_t;

typedef struct _viv_preview_s
{
    HBITMAP hbitmap;
    UINT wide, high; // raster size
    UINT image_wide, image_high; // original size after EXIF orientation
    BOOL defer_detail;
    /* The raster is exactly the size the window paints this image at, built by
       a prefetch. It needs no scaling on the UI thread and must not be replaced
       by a full frame of the same size (that would only make the picture
       wobble); full resolution is kept for zoom/copy/print. */
    BOOL display;
} _viv_preview_t;

typedef struct _viv_playlist_s
{
	struct _viv_playlist_s *next;
	struct _viv_playlist_s *prev;
	WIN32_FIND_DATA fd;
	
}_viv_playlist_t;

typedef struct _viv_command_s
{
	const char *name;
	WORD flags;
	BYTE menu_id;
	WORD command_id;
}_viv_command_t;

typedef struct _viv_default_key_s
{
	WORD command_id;
	WORD key_flags;
	
}_viv_default_key_t;

typedef struct _viv_nav_item_s
{
	WIN32_FIND_DATA fd;
	struct _viv_nav_item_s *next;
	
}_viv_nav_item_t;

typedef struct _viv_webp_s
{
    _viv_load_job_t *job;
	DWORD wide;
	DWORD high;
	HDC screen_hdc;
	HDC mem_hdc;
	int has_alpha;
	int frame_index;
	DWORD frame_count;
	DWORD last_delay;
	int orientation;
	
}_viv_webp_t;

static void _viv_update_title(void);
static void _viv_on_size(void);
static LRESULT CALLBACK _viv_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static LRESULT CALLBACK _viv_fullscreen_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static void _viv_command_with_is_key_repeat(int command,int is_key_repeat);
static void _viv_command(int command);
static BOOL _viv_detail_required(const WIN32_FIND_DATA *fd);
static BOOL _viv_request_full_detail(UINT command);
static void _viv_complete_detail_actions(void);
static void _viv_drop_detail_actions(void);
#define FYTO_DETAIL_ACTION_EXECUTE (WM_APP+163)
static int _viv_process_install_command_line_options(wchar_t *cl);
static void _viv_process_command_line(wchar_t *cl);
static int _viv_init(int nCmdShow);
static void _viv_kill(void);
static void _viv_exit(void);
static int _viv_next(int prev,int reset_slideshow_timer,int is_preload,int wait_for_current_load);
static void _viv_next_manual(int prev, int repeat);
static void _viv_home(int end,int is_preload);
static int _viv_is_valid_filename(WIN32_FIND_DATA *fd);
static int _viv_is_msg(MSG *msg);
static void _viv_view_set(int view_x,int view_y,int invalidate);
static void _viv_slideshow(void);
static void _viv_toggle_fullscreen(void);
static void _viv_get_render_size(int *prw,int *prh);
static void _viv_set_custom_rate(void);
static void _viv_set_rate(int rate);
static void _viv_rename(void);
static void _viv_delete(int permanently);
static void _viv_copy(int cut);
static void _viv_copy_filename(void);
static void _viv_set_clipboard_image(void);
static void _viv_copy_image(void);
static int _viv_is_key_state(int control,int shift,int alt);
static CLIPFORMAT _viv_get_CF_PREFERREDDROPEFFECT(void);
static void _viv_pause(void);
static int _viv_fd_compare(const WIN32_FIND_DATA *a,const WIN32_FIND_DATA *b);
static void _viv_open(WIN32_FIND_DATA *fd,int is_preload);
static BOOL _viv_open_from_filename(const wchar_t *filename);
static void _viv_increase_rate(int dec);
static void _viv_file_preview(void);
static void _viv_file_print(void);
static void _viv_file_set_desktop_wallpaper(void);
static void _viv_edit_rotate(int counterclockwise);
static void _viv_file_edit(void);
static void _viv_open_file_location(void);
static void _viv_properties(void);
static void _viv_doing_cancel(void);
static const char *_viv_get_copydata_string(const char *p,const char *e,wchar_t *buf,int bufsize);
static void _viv_blank(void);
static void _viv_options(void);
static INT_PTR CALLBACK _viv_options_proc(HWND hwndDlg,UINT uMsg,WPARAM wParam,LPARAM lParam);
static INT_PTR CALLBACK _viv_options_general_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static INT_PTR CALLBACK _viv_options_view_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static INT_PTR CALLBACK _viv_options_controls_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static INT_PTR CALLBACK _viv_options_about_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static void _viv_install_association_by_extension(const char *association,const char *description,const char *icon_location);
static void _viv_uninstall_association_by_extension(const char *association);
static int _viv_is_association(const char *association);
static int _viv_get_registry_string(HKEY hkey,const utf8_t *value,wchar_t *wbuf,int size_in_wchars);
static int _viv_set_registry_string(HKEY hkey,const utf8_t *value,const wchar_t *wbuf);
static void _viv_check_menus(HMENU hmenu);
static void _viv_increase_animation_rate(int dec);
static void _viv_reset_animation_rate(void);
static void _viv_timer_start(void);
static void _viv_mousemove(void);
static void _viv_update_src_pixel(int force,int update_statusbar);
static void _viv_animation_pause(void);
static void _viv_frame_step(void);
static void _viv_frame_prev(void);
static void _viv_view_1to1(void);
static void _viv_toggle_fit_100(void);
static void _viv_playlist_clearall(void);
static void _viv_playlist_add_current_if_empty(void);
static _viv_playlist_t *_viv_playlist_add(const WIN32_FIND_DATA *fd);
static void _viv_playlist_add_path(const wchar_t *full_path_and_filename);
static void _viv_playlist_add_filename(const wchar_t *filename);
static void _viv_playlist_delete(const WIN32_FIND_DATA *fd);
static void _viv_playlist_rename(const wchar_t *old_filename,const wchar_t *new_filename);
static void _viv_timer_stop(void);
static int _viv_is_window_maximized(HWND hwnd);
static INT_PTR CALLBACK _viv_custom_rate_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static INT_PTR CALLBACK _viv_about_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static INT_PTR CALLBACK fyto_licenses_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static void _viv_update_frame(const RECT *target);
static void _viv_update_ontop(void);
static void _viv_update_prevent_sleep(void);
static void _viv_dst_pos_set(int x,int y);
static void _viv_dst_zoom_set(int x,int y);
static void _viv_frame_skip(int size);
static DWORD WINAPI _viv_load_image_thread_proc(void *param);
static _viv_reply_t *_viv_reply_add(_viv_load_job_t *job,DWORD type,DWORD size,void *data);
static void _viv_reply_clear_all(void);
static void _viv_reply_free(_viv_reply_t *e);
static void _viv_controls_show(int show);
static void _viv_status_show(int show);
static void _viv_status_update(void);
static void _viv_status_set(int part,const wchar_t *text);
static int _viv_get_status_high(void);
static int _viv_get_controls_high(void);
static LRESULT CALLBACK _viv_rebar_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static LRESULT CALLBACK _viv_status_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static int _viv_toolbar_get_wide(void);
static void _viv_toolbar_update_buttons(void);
static void _viv_status_set_temp_text(wchar_t *text);
static void _viv_status_update_temp_pos_zoom(void);
static void _viv_status_update_temp_animation_rate(void);
static void _viv_zoom_in(int out,int have_xy,int x,int y);
static void _viv_status_update_slideshow_rate(void);
static void _viv_options_treeview_changed(HWND hwnd);
static void _viv_command_line_options(void);
static void _viv_install_association(DWORD flags);
static void _viv_uninstall_association(DWORD flags);
static void _viv_view_scroll(int mx,int my);
static void _viv_options_update_sheild(HWND hwnd);
static void _viv_update_color_button_bitmap(HWND hwnd);
static void _viv_delete_color_button_bitmap(HWND hwnd);
static int _viv_convert_menu_ini_name_ch(int ch);
static utf8_t *_viv_cat_command_menu_ini_name_path(utf8_t *buf,int menu_index);
static void _viv_get_menu_display_name(wchar_t *buf,const utf8_t *menu_name);
static void _viv_get_command_name(wchar_t *wbuf,int command_index);
static int _viv_command_index_from_command_id(int command_id);
static void _viv_cat_command_menu_path(wchar_t *wbuf,int menu_index);
static int _viv_vk_to_text(wchar_t *wbuf,int vk);
static void _viv_cat_key_mod(wchar_t *wbuf,int vk,const utf8_t *default_keytext);
static void _viv_get_key_text(wchar_t *wbuf,DWORD keyflags);
static HMENU _viv_create_menu(void);
struct _viv_key_list_s;
static void _viv_key_add(struct _viv_key_list_s *key_list,int command_index,DWORD keyflags);
static void _viv_key_clear(struct _viv_key_list_s *key_list,int command_index);
static void _viv_key_list_copy(struct _viv_key_list_s *dst,const struct _viv_key_list_s *src);
static void _viv_key_clear_all(struct _viv_key_list_s *list);
static void _viv_key_list_init(struct _viv_key_list_s *list);
static void _viv_options_key_list_sel_change(HWND hwnd,int previous_key_index);
static void _viv_options_remove_key(HWND hwnd);
static void _viv_options_edit_key(HWND hwnd,int key_index);
static INT_PTR CALLBACK _viv_edit_key_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static LRESULT CALLBACK _viv_edit_key_edit_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static int _viv_get_current_key_mod_flags(void);
static void _viv_options_edit_key_changed(HWND hwnd);
static void _viv_edit_key_set_key(HWND hwnd,DWORD key_flags);
static void _viv_key_remove(struct _viv_key_list_s *keylist,int command_index,DWORD keyflags);
static void _viv_edit_key_remove_currently_used_by(struct _viv_key_list_s *keylist,DWORD keyflags);
static void _viv_close_existing_process(void);
static void _viv_uninstall_delete_file(const wchar_t *path,const utf8_t *filename);
static int _viv_is_start_menu_shortcuts(void);
static void _viv_install_start_menu_shortcuts(void);
static void _viv_uninstall_start_menu_shortcuts(void);
static void _viv_append_admin_param(wchar_t *wbuf,const utf8_t *param);
static void _viv_install_copy_file(const wchar_t *install_path,const wchar_t *temp_path,const utf8_t *filename,int critical);
static INT_PTR CALLBACK _viv_rename_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static void _viv_shuffle_playlist(void);
static void _viv_show_jumpto(void);
static LRESULT CALLBACK _viv_jumpto_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static void _viv_jumpto_on_size(HWND hwnd);
static void _viv_jumpto_on_search(HWND hwnd);
static void _viv_jumpto_open_sel(HWND hwnd);
static void _viv_nav_item_free_all(void);
static void _viv_nav_item_add(WIN32_FIND_DATA *fd);
static int _viv_nav_compare(const _viv_nav_item_t *a,const _viv_nav_item_t *b);
static void _viv_add_current_path_to_playlist(void);
static void _viv_search_everything(int add);
static int _viv_send_everything_search(HWND parent,int add,int randomize,const wchar_t *search);
static INT_PTR CALLBACK _viv_search_everything_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
static int _viv_playlist_shuffle_index_from_fd(const WIN32_FIND_DATA *fd);
static void _viv_do_initial_shuffle(void);
static _viv_playlist_t *_viv_playlist_from_fd(const WIN32_FIND_DATA *fd);
static int _viv_compare_id(const WIN32_FIND_DATA *a,const WIN32_FIND_DATA *b);
static int _viv_fd_compare_name(const WIN32_FIND_DATA *a,const WIN32_FIND_DATA *b);
static int _viv_fd_compare_path_and_name(const WIN32_FIND_DATA *a,const WIN32_FIND_DATA *b);
static void _viv_update_1to1_scroll(int x,int y);
static HBITMAP _viv_orientate_hbitmap(HBITMAP hbitmap,int counterclockwise);
static void _viv_send_random_everything_search(void);
static void _viv_do_mousewheel_action(int action,int delta,int x,int y);
static void _viv_mipmap_free(_viv_mipmap_t *mipmap);
static void _viv_queue_clear(void);
static void _viv_clear(void);
static void _viv_process_pending_clear(void);
static void _viv_clear_loading_preload(void);
static void _viv_clear_preload(void);
// cache budget (defined next to the render slots, used by the paint path above)
static UINT64 _viv_frame_chain_bytes(UINT wide, UINT high, UINT frames);
static UINT64 _viv_cache_footprint(void);
static BOOL _viv_cache_evict_one(BOOL allow_frames);
static BOOL _viv_cache_reserve(UINT64 need);
static void _viv_clear_preload_frames(void);
static HBITMAP _viv_get_mipmap(HBITMAP hbitmap,int image_wide,int image_high,int render_wide,int render_high,int *pmip_wide,int *pmip_high,_viv_mipmap_t **out_mip, BOOL top_down);
static void _viv_preload_next(void);
static void _viv_schedule_directory_scan(void);
static void _viv_replay_directory_navigation(BOOL fresh);
static void _viv_finish_directory_navigation(void);
static HBITMAP _viv_make_half_bitmap(HBITMAP source, int wide, int high, int half_wide, int half_high, BOOL top_down);
static void _viv_start_first_frame(void);
static void _viv_activate_preload(void);
static int _viv_webp_info_proc(_viv_webp_t *viv_webp,DWORD frame_count,DWORD wide,DWORD high,int has_alpha);
static int _viv_webp_frame_proc(_viv_webp_t *viv_webp,BYTE *pixels,int delay);
static void _viv_clear_frames(_viv_frame_t *frames,int loaded_count);
static void viv_copy_current_image_to_last_image(void);
static void _viv_activate_last(void);
static void _viv_clear_last(void);
static void _viv_clear_last_frames(void);
static void _viv_refresh(void);
static void _viv_show_cursor(void);
static void _viv_hide_cursor(void);
static int _viv_should_show_cursor(void);
static void _viv_update_show_cursor(void);
static void _viv_start_hide_cursor_timer(void);
static void _viv_wheel_hook_install(void);
static void _viv_wheel_hook_remove(void);

static int _viv_main(int nCmdShow);
static void _viv_get_exe_filename(wchar_t filename[STRING_SIZE]);
static void _viv_do_left_click_action(int action);
static void _viv_start_move_window(void);
static int _viv_ceil(double x);
static void _viv_center_listbox_item(HWND listbox_hwnd,int item_index);
static void _viv_stretch_blt(HDC dst_hdc,int dst_x,int dst_y,int dst_wide,int dst_high,HDC src_hdc,int src_wide,int src_high,int clip_x,int clip_y,int clip_wide,int clip_high);
static BOOL _viv_StretchBltStitch(HDC hdcDest,int xDest,int yDest,int wDest,int hDest,HDC hdcSrc,int xSrc,int ySrc,int wSrc,int hSrc,DWORD rop,int clip_x,int clip_y,int clip_wide,int clip_high);
static BOOL _viv_get_src_pixel_pos(int client_x,int client_y,POINT *out_src_pt);
static void _viv_get_src_pixel_rgb(int src_x,int src_y,COLORREF *out_colorref);
static int _viv_clamp_zoom_pos(int zoom_pos);
static BOOL _viv_open_preload(void);
//static void _viv_get_tooltip(void);
//static void _viv_tooltip_hide(void);
//static void _viv_tooltip_update(void);
//static void _viv_tooltip_update_track_position(void);

static HMODULE _viv_stobject_hmodule = 0;
static _viv_playlist_t *_viv_playlist_start = 0;
static _viv_playlist_t *_viv_playlist_last = 0;
static int _viv_playlist_count = 0;
static _viv_playlist_t **_viv_playlist_shuffle_indexes = 0;
static int _viv_playlist_shuffle_allocated = 0;
static LARGE_INTEGER _viv_playlist_id = {0};
static HWND _viv_hwnd = 0;
static HWND _viv_status_hwnd = 0;
static HWND _viv_toolbar_hwnd = 0;
static HWND _viv_rebar_hwnd = 0;
//static HWND _viv_tooltip_hwnd = 0;
static HIMAGELIST _viv_toolbar_image_list = 0;
static HANDLE _viv_mutex = 0;
//static float _viv_animation_rates[] = {0.085899f,0.107374f,0.134218f,0.167772f,0.209715f,0.262144f,0.327680f,0.409600f,0.512000f,0.640000f,0.800000f,1.000000f,1.250000f,1.562500f,1.953125f,2.441406f,3.051758f,3.814697f,4.768372f,5.960464f,7.450581f,9.313226f}; // natural curve.
static float _viv_animation_rates[] = {0.125000f,0.142857f,0.166667f,0.200000f,0.250000f,0.333333f,0.500000f,0.571429f,0.666667f,0.800000f,1.000000f,1.250000f,1.500000f,1.750000f,2.000000f,3.000000f,4.000000f,5.000000f,6.000000f,7.000000f,8.000000f}; // fixed animation rates
#define _VIV_ANIMATION_RATE_MAX	(sizeof(_viv_animation_rates) / sizeof(float))
#define _VIV_ANIMATION_RATE_ONE	10
static int _viv_animation_rate_pos = _VIV_ANIMATION_RATE_ONE;
static BYTE _viv_animation_play = 1; // play or pause animations
static BYTE _viv_middle_click_pending = 0;
static BYTE _viv_explicit_fit = 0;
static BYTE _viv_1to1 = 0; // temporarily show the image with 100% scaling
static BYTE _viv_have_old_zoom = 0; // restore this zoom level after leaving 1:1 mode.
static int _viv_old_zoom_pos = 0; // restore this zoom level after leaving 1:1 mode.
WIN32_FIND_DATA *_viv_current_fd = 0; // the current image find data including the full path and filename.
WIN32_FIND_DATA *_viv_preload_fd = 0;
static int _viv_view_x = 0; // the current image offset in pixels
static int _viv_view_y = 0; // the current image offset in pixels
static double _viv_view_ix = 0.0; // the current image offset in percent, used when resizing the window
static double _viv_view_iy = 0.0; // the current image offset in percent, used when resizing the window
static int _viv_zoom_pos = 0; // the current zoom level
static float _viv_zoom_presets[_VIV_ZOOM_MAX] = {0.004815f,0.019215f,0.043060f,0.076120f,0.118079f,0.168530f,0.226989f,0.292893f,0.365607f,0.444430f,0.528603f,0.617316f,0.709715f,0.804909f,0.901983f,1.000000f}; // (1 - cos(((float)(x+1) * 1.570796f) / _VIV_ZOOM_MAX)) // this is missing cos((1 * 1.570796f) / _VIV_ZOOM_MAX), which is too small
static ULONG_PTR os_GdiplusToken; // gdiplus handle
static int _viv_image_wide = 0; // current image width
static int _viv_image_high = 0; // current image width
static int _viv_frame_count = 0; // current image frame count, 1 for static image, > 1 for animation
static int _viv_frame_loaded_count = 0; // number of loaded frames, can be less than _viv_frame_count
static int _viv_frame_position = 0; // the current frame position
static BYTE _viv_frame_looped = 0; // all frames have been displayed for this animation
static BYTE _viv_is_slideshow_timeup = 0; // the slideshow timer has expired, but we are still showing an animation at least once.
static _viv_preview_t _viv_preview;
typedef struct fyto_detail_action_s {struct fyto_detail_action_s *next;UINT command;} fyto_detail_action_t;
static fyto_detail_action_t *_viv_detail_head,*_viv_detail_tail;
static WIN32_FIND_DATA _viv_detail_fd;
static BOOL _viv_detail_requested;
static unsigned _viv_detail_generation;
static struct {
    WIN32_FIND_DATA file;
    _viv_preview_t image;
    unsigned used;
} _viv_recent_previews[64];
static unsigned _viv_recent_preview_slot;
typedef struct _viv_directory_s
{
    HANDLE thread, changes;
    HWND hwnd;
    wchar_t folder[STRING_SIZE];
    WIN32_FIND_DATA *files;
    size_t count;
    BYTE sort, ascending;
    volatile LONG cancelled;
    BOOL ready, limited;
    DWORD completed_at;
    WIN32_FIND_DATA origin, before, after, first, last;
} _viv_directory_t;

static _viv_directory_t *_viv_directory_scan, *_viv_directory_cache;
static BOOL _viv_directory_changed(const _viv_directory_t *directory);
enum { FYTO_NAV_PREVIOUS = 1, FYTO_NAV_WRAP = 2, FYTO_NAV_WHEEL = 4 };
static BYTE _viv_directory_steps[128];
static unsigned _viv_directory_step_count;
static BYTE _viv_navigation_in_flight;
static BOOL _viv_dispatching_navigation;
static _viv_frame_t *_viv_frames = 0; // the frames that make up an image, could be more than one for animations.
static VIV_UINT64 _viv_timer_tick = 0; // the current tick for the current frame.
static BYTE _viv_is_animation_timer = 0; // animation timer started?
static VIV_UINT64 _viv_animation_timer_tick_start = 0; // the current start tick
static BYTE _viv_doing = _VIV_DOING_NOTHING; // current mouse action, such as drag to scroll image
static int _viv_doing_x;
static int _viv_doing_y;
static int _viv_mdoing_x;
static int _viv_mdoing_y;
static BYTE _viv_fullscreen_is_maxed = 0;
static BYTE _viv_is_fullscreen = 0;
// The fit envelope survives portrait/landscape navigation; Snap owns its geometry.
static int _viv_fit_box_wide, _viv_fit_box_high;
static RECT _viv_fit_last_rect, _viv_move_start_rect;
static BYTE _viv_fit_last_valid;
static HMONITOR _viv_fit_monitor;
static RECT _viv_fit_monitor_work;
static BYTE _viv_in_sizemove,_viv_changing_frame;
static BYTE _viv_user_sized_window,_viv_fit_for_navigation;
static int _viv_manual_long_edge;
static void _viv_remember_manual_size(void);
#define FYTO_REFIT_WINDOW (WM_APP+26)
#define FYTO_DIRECTORY_READY (WM_APP+27)
#define FYTO_NAVIGATION_CONTINUE (WM_APP+28)

static BYTE _viv_fitting_window;
static void _viv_fit_image_window(void);
static void _viv_set_view_mode(BOOL standard);

static int fyto_toggle_mode_command(void)
{
    return config_show_menu || config_show_caption || config_show_controls || config_show_status
        ? VIV_ID_VIEW_PRESET_1 : VIV_ID_VIEW_PRESET_3;
}
static BOOL _viv_window_arranged(HWND hwnd)
{
    typedef BOOL (WINAPI *is_arranged_t)(HWND);
    static is_arranged_t fn;
    static int initialized;
    if(!initialized) { fn=(is_arranged_t)GetProcAddress(GetModuleHandleW(L"user32.dll"),"IsWindowArranged"); initialized=1; }
    if(fn && fn(hwnd))return TRUE;
    {
        RECT r;MONITORINFO mi;mi.cbSize=sizeof(mi);
        if(GetWindowRect(hwnd,&r) && GetMonitorInfo(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&mi)){
            if(_viv_fit_last_valid && EqualRect(&r,&_viv_fit_last_rect))return FALSE;
            return fyto_fixed_tile(r.left,r.top,r.right,r.bottom,mi.rcWork.left,mi.rcWork.top,mi.rcWork.right,mi.rcWork.bottom,MulDiv(12,os_logical_high,96));
        }
    }
    return FALSE;
}
static RECT _viv_fullscreen_rect;
static int _viv_fullscreen_zoom_offset = 0;
static BYTE _viv_is_slideshow = 0;
static BYTE _viv_is_hide_cursor_timer = 0;
static CLIPFORMAT _viv_CF_PREFERREDDROPEFFECT = 0; // copy or move? clipboard operation
static WORD _viv_slideshow_rate_presets[] = {250,500,1000,2000,3000,4000,5000,6000,7000,8000,9000,10000,20000,30000,40000,50000,60000};
#define _VIV_SLIDESHOW_RATE_PRESET_COUNT (sizeof(_viv_slideshow_rate_presets) / sizeof(WORD))
static BYTE _viv_is_cursor_shown = 1;
static int _viv_mousemove_x = -1;
static int _viv_mousemove_y = -1;
static BYTE _viv_in_popup_menu = 0;
static GUID _viv_FrameDimensionTime = {0x6aedbd6d,0x3fb5,0x418a,{0x83,0xa6,0x7f,0x45,0x22,0x9d,0xc8,0x72}};
static HMENU _viv_hmenu = 0;
static int _viv_dst_pos_x = 500;
static int _viv_dst_pos_y = 500;
#define _VIV_DST_ZOOM_MAX	139
static float *_viv_dst_zoom_values;
#define _VIV_DST_ZOOM_ONE	82
static int _viv_dst_zoom_x_pos = _VIV_DST_ZOOM_ONE;
static int _viv_dst_zoom_y_pos = _VIV_DST_ZOOM_ONE;
static CRITICAL_SECTION _viv_cs;
static _viv_load_job_t *_viv_active_load = NULL, *_viv_retired_load = NULL;
#define _viv_load_image_thread (_viv_active_load ? _viv_active_load->thread : NULL)
#define _viv_load_image_filename (_viv_active_load ? _viv_active_load->filename : NULL)
static BYTE _viv_load_is_preload = 0;
static WIN32_FIND_DATA *_viv_load_image_next_fd = NULL;
static WIN32_FIND_DATA _viv_requested_fd;
/* Remember an intentional skip until a new foreground selection is made. */
static WIN32_FIND_DATA _viv_skipped_prefetch_fd;
static int _viv_wheel_navigation;
static int _viv_wheel_delta;
// While set, queued navigation steps are accumulated and replayed once, so a
// fast wheel scroll moves straight to the final image.
static int _viv_navigation_batching;
static BYTE _viv_load_image_next_is_preload = 0;
static volatile int _viv_load_image_terminate = 0;
static _viv_reply_t *_viv_reply_start = 0;
static _viv_reply_t *_viv_reply_last = 0;
static wchar_t *_viv_status_temp_text = 0;
static const utf8_t *_viv_options_page_names[] = {"General","View","Controls","About"};
static int _viv_options_tab_ids[] = {IDC_TAB1,IDC_TAB2,IDC_TAB3,IDC_TAB4};
static int _viv_options_dialog_ids[] = {IDD_GENERAL,IDD_VIEW,IDD_CONTROLS,IDD_ABOUTPAGE};
#define _VIV_OPTIONS_PAGE_COUNT	(sizeof(_viv_options_dialog_ids) / sizeof(int))
static int _viv_options_page_ids[] = {VIV_ID_OPTIONS_GENERAL,VIV_ID_OPTIONS_VIEW,VIV_ID_OPTIONS_CONTROLS,VIV_ID_OPTIONS_ABOUT};
static DLGPROC _viv_options_page_procs[] = {_viv_options_general_proc,_viv_options_view_proc,_viv_options_controls_proc,_viv_options_about_proc};
static HFONT _viv_about_hfont = 0;
static wchar_t *_viv_last_open_file = 0;
static wchar_t *_viv_last_open_folder = 0;
static _viv_nav_item_t **_viv_nav_items = 0;
static _viv_nav_item_t *__viv_nav_item_start = 0;
static _viv_nav_item_t *_viv_nav_item_last = 0;
static int _viv_nav_item_count = 0;
static wchar_t *_viv_random = 0; // temp shuffle.
static DWORD _viv_random_tot_results = 0xffffffff;
static DWORD _viv_everything_request_flags = 0;
static BYTE _viv_is_timer_queue_timer = 0;
static HANDLE _viv_timer_queue_timer_handle;
static BYTE _viv_is_animation_timer_event = 0;
static BYTE _viv_is_animation_paint = 0;
static BYTE _viv_preload_state = 0; // 0 = loading, 1=complete, 2=failed
static int _viv_preload_image_wide = 0; // current image width
static int _viv_preload_image_high = 0; // current image height
static int _viv_preload_frame_count = 0; // current image frame count, 1 for static image, > 1 for animation
static int _viv_preload_frame_loaded_count = 0; // number of loaded frames, can be less than _viv_frame_count
static _viv_preview_t _viv_preload_preview;
static _viv_frame_t *_viv_preload_frames = 0; // the frames that make up an image, could be more than one for animations.
static BYTE _viv_last_is_prev = 0; // preload next or previous?
static BYTE _viv_preload_is_prev = 0; // preload next or previous?
static BYTE _viv_should_activate_preload_on_load = 0;
static _viv_frame_t *_viv_pending_clear_frames = NULL;
static int _viv_pending_clear_frame_loaded_count = 0;
static WIN32_FIND_DATA *_viv_last_fd = 0; // the last find data including the full path and filename.
static WIN32_FIND_DATA *_viv_frame_fd = 0; // the frame fd, may differ to the current fd because we change the title before the frames are loaded.
static WIN32_FIND_DATA *_viv_load_fd = 0; // the load fd
static int _viv_last_image_wide = 0; // last image width
static int _viv_last_image_high = 0; // last image height
static int _viv_last_frame_count = 0; // last image frame count, 1 for static image, > 1 for animation (all frames are loaded)
static _viv_frame_t *_viv_last_frames = 0; // the last frames that make up an image, could be more than one for animations.
static BYTE _viv_load_image_allow_draw = 0; // allow the image to show if it loaded successfully after the load was terminated.
static LRESULT (CALLBACK *_viv_old_status_proc)(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam) = NULL; // old status bar proc
static BYTE _viv_prevent_on_size = 0; // don't process WM_SIZE changes.
static BYTE _viv_file_not_found = 0; // the current file was not found. -filename is shown in the window caption.
static BYTE _viv_load_failed = 0; // the current file failed to load. -filename is shown in the window caption.
static BYTE _viv_is_tracking_mouse = 0; // currently tracking mouse movement over our window.
static BYTE _viv_is_mouseover = 0; // mouse is currently over our window.
static BYTE _viv_prevent_on_deactivate = 0; // prevent handling of deactivate in WM_ACTIVATE.
static BYTE _viv_jump_ret = 0;
static int _viv_load_frame_count = 0; // the number of frames loaded, while loading.
static int _viv_src_pixel_x = -1;
static int _viv_src_pixel_y = -1;
static BYTE _viv_src_pixel_r = 0;
static BYTE _viv_src_pixel_g = 0;
static BYTE _viv_src_pixel_b = 0;
static BYTE _viv_is_prevent_sleep = 0;
//static BYTE _viv_is_alt = 0;

// MF_OWNERDRAW = don't show in menu.
static _viv_command_t _viv_commands[] = 
{
	{"&File",MF_POPUP,_VIV_MENU_ROOT,_VIV_MENU_FILE},

	{"&Open File...",MF_STRING,_VIV_MENU_FILE,VIV_ID_FILE_OPEN_FILE},
	{"Open &Folder...",MF_STRING,_VIV_MENU_FILE,VIV_ID_FILE_OPEN_FOLDER},
	{"Open Everything &Search...",MF_STRING|MF_OWNERDRAW,_VIV_MENU_FILE,VIV_ID_FILE_OPEN_EVERYTHING_SEARCH},
	{"&Add File...",MF_STRING|MF_OWNERDRAW,_VIV_MENU_FILE,VIV_ID_FILE_ADD_FILE},
	{"Add Folder...",MF_STRING|MF_OWNERDRAW,_VIV_MENU_FILE,VIV_ID_FILE_ADD_FOLDER},
	{"Add Everything Search...",MF_STRING|MF_OWNERDRAW,_VIV_MENU_FILE,VIV_ID_FILE_ADD_EVERYTHING_SEARCH},
	{0,MF_SEPARATOR,_VIV_MENU_FILE,0},
	{"Open F&ile Location...",MF_STRING,_VIV_MENU_FILE,VIV_ID_FILE_OPEN_FILE_LOCATION},
	{"&Print...",MF_STRING,_VIV_MENU_FILE,VIV_ID_FILE_PRINT},
	{"Set &Desktop Wallpaper",MF_STRING,_VIV_MENU_FILE,VIV_ID_FILE_SET_DESKTOP_WALLPAPER},
	{"&Close",MF_STRING|MF_OWNERDRAW,_VIV_MENU_FILE,VIV_ID_FILE_CLOSE}, // this just clears the image.
	{0,MF_SEPARATOR,_VIV_MENU_FILE,0},
	{"&Delete",MF_STRING|MF_DELETE,_VIV_MENU_FILE,VIV_ID_FILE_DELETE},
	{"Delete (Recycle)",MF_STRING|MF_OWNERDRAW,_VIV_MENU_FILE,VIV_ID_FILE_DELETE_RECYCLE},
	{"Delete (Permanently)",MF_STRING|MF_OWNERDRAW,_VIV_MENU_FILE,VIV_ID_FILE_DELETE_PERMANENTLY},
	{"&Rename",MF_STRING,_VIV_MENU_FILE,VIV_ID_FILE_RENAME},
	{"P&roperties",MF_STRING,_VIV_MENU_FILE,VIV_ID_FILE_PROPERTIES},
	{0,MF_SEPARATOR,_VIV_MENU_FILE,0},
	{"E&xit",MF_STRING,_VIV_MENU_FILE,VIV_ID_FILE_EXIT},
	
	{"&Edit",MF_POPUP,_VIV_MENU_ROOT,_VIV_MENU_EDIT},

	{"Cu&t",MF_STRING,_VIV_MENU_EDIT,VIV_ID_EDIT_CUT},
	{"&Copy",MF_STRING,_VIV_MENU_EDIT,VIV_ID_EDIT_COPY},
	{"Copy Filename",MF_STRING|MF_OWNERDRAW,_VIV_MENU_EDIT,VIV_ID_EDIT_COPY_FILENAME},
	{"Cop&y Image",MF_STRING,_VIV_MENU_EDIT,VIV_ID_EDIT_COPY_IMAGE},
	{"&Paste",MF_STRING|MF_OWNERDRAW,_VIV_MENU_EDIT,VIV_ID_EDIT_PASTE},
	{0,MF_SEPARATOR,_VIV_MENU_EDIT,0},
	{"Rotate &Cloc&kwise",MF_STRING,_VIV_MENU_EDIT,VIV_ID_EDIT_ROTATE_90},
	{"Rotate Cou&nterclockwise",MF_STRING,_VIV_MENU_EDIT,VIV_ID_EDIT_ROTATE_270},
	{0,MF_SEPARATOR,_VIV_MENU_EDIT,0},
	{"Copy to &Folder...",MF_STRING,_VIV_MENU_EDIT,VIV_ID_EDIT_COPY_TO},
	{"Mo&ve to Folder...",MF_STRING,_VIV_MENU_EDIT,VIV_ID_EDIT_MOVE_TO},

	{"&View",MF_POPUP,_VIV_MENU_ROOT,_VIV_MENU_VIEW},
	
	{"Caption",MF_STRING|MF_OWNERDRAW,_VIV_MENU_VIEW,VIV_ID_VIEW_CAPTION},
	{"Frame",MF_STRING|MF_OWNERDRAW,_VIV_MENU_VIEW,VIV_ID_VIEW_THICKFRAME},
	{"&Menu",MF_STRING,_VIV_MENU_VIEW,VIV_ID_VIEW_MENU},
//	{0,MF_SEPARATOR,_VIV_MENU_VIEW,0},
	{"&Preset",MF_POPUP,_VIV_MENU_VIEW,_VIV_MENU_VIEW_PRESET},
	{"&Minimal",MF_STRING,_VIV_MENU_VIEW_PRESET,VIV_ID_VIEW_PRESET_1},
	{"&Normal",MF_STRING,_VIV_MENU_VIEW_PRESET,VIV_ID_VIEW_PRESET_3},
	{0,MF_SEPARATOR,_VIV_MENU_VIEW,0},
	{"F&ullscreen",MF_STRING,_VIV_MENU_VIEW,VIV_ID_VIEW_FULLSCREEN},
	{"&Slideshow",MF_STRING,_VIV_MENU_VIEW,VIV_ID_VIEW_SLIDESHOW},
	{"&Window Size",MF_POPUP,_VIV_MENU_VIEW,_VIV_MENU_VIEW_WINDOW_SIZE},
	{"50%",MF_STRING,_VIV_MENU_VIEW_WINDOW_SIZE,VIV_ID_VIEW_WINDOW_SIZE_50},
	{"100%",MF_STRING,_VIV_MENU_VIEW_WINDOW_SIZE,VIV_ID_VIEW_WINDOW_SIZE_100},
	{"200%",MF_STRING,_VIV_MENU_VIEW_WINDOW_SIZE,VIV_ID_VIEW_WINDOW_SIZE_200},
	{"&Auto Fit",MF_STRING,_VIV_MENU_VIEW_WINDOW_SIZE,VIV_ID_VIEW_WINDOW_SIZE_AUTO_FIT},
	{"&Refresh",MF_STRING,_VIV_MENU_VIEW,VIV_ID_VIEW_REFRESH},
	{0,MF_SEPARATOR,_VIV_MENU_VIEW,0},
	{"&Allow Shrinking",MF_STRING,_VIV_MENU_VIEW,VIV_ID_VIEW_ALLOW_SHRINKING},
	{"&Keep Aspect Ratio",MF_STRING,_VIV_MENU_VIEW,VIV_ID_VIEW_KEEP_ASPECT_RATIO},
	{"&Fill Window",MF_STRING,_VIV_MENU_VIEW,VIV_ID_VIEW_FILL_WINDOW},
	{"1:1",MF_STRING,_VIV_MENU_VIEW,VIV_ID_VIEW_1TO1},
	{"Toggle Fit / 100%",MF_STRING,_VIV_MENU_VIEW,VIV_ID_VIEW_TOGGLE_FIT_100},
	{"EXIF Information",MF_STRING,_VIV_MENU_VIEW,VIV_ID_VIEW_EXIF},
	{"&Best Fit",MF_STRING|MF_OWNERDRAW,_VIV_MENU_VIEW,VIV_ID_VIEW_BESTFIT},
	{0,MF_SEPARATOR,_VIV_MENU_VIEW,0},
	{"Pa&n && Scan",MF_POPUP,_VIV_MENU_VIEW,_VIV_MENU_VIEW_PANSCAN},
	{"&Increase Size",MF_STRING,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_INCREASE_SIZE},
	{"&Decrease Size",MF_STRING,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_DECREASE_SIZE},
	{"I&ncrease Width",MF_STRING,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_INCREASE_WIDTH},
	{"D&ecrease Width",MF_STRING,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_DECREASE_WIDTH},
	{"In&crease Height",MF_STRING,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_INCREASE_HEIGHT},
	{"De&cre&ase Height",MF_STRING,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_DECREASE_HEIGHT},
	{"&Zoom",MF_POPUP,_VIV_MENU_VIEW,_VIV_MENU_VIEW_ZOOM},
	{"Zoom &In",MF_STRING,_VIV_MENU_VIEW_ZOOM,VIV_ID_VIEW_ZOOM_IN},
	{"Zoom &Out",MF_STRING,_VIV_MENU_VIEW_ZOOM,VIV_ID_VIEW_ZOOM_OUT},
	{"&Reset",MF_STRING,_VIV_MENU_VIEW_ZOOM,VIV_ID_VIEW_ZOOM_RESET},
	{0,MF_SEPARATOR,_VIV_MENU_VIEW_PANSCAN,0},
	{"Move &Up",MF_STRING,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_MOVE_UP},
	{"Move &Down",MF_STRING,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_MOVE_DOWN},
	{"Move &Left",MF_STRING,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_MOVE_LEFT},
	{"Move &Right",MF_STRING,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_MOVE_RIGHT},
	{"Move Up Left",MF_STRING|MF_OWNERDRAW,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_MOVE_UP_LEFT},
	{"Move Up Right",MF_STRING|MF_OWNERDRAW,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_MOVE_UP_RIGHT},
	{"Move Down Left",MF_STRING|MF_OWNERDRAW,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_MOVE_DOWN_LEFT},
	{"Move Down Right",MF_STRING|MF_OWNERDRAW,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_MOVE_DOWN_RIGHT},
	{"Move Cen&ter",MF_STRING,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_MOVE_CENTER},
	{0,MF_SEPARATOR,_VIV_MENU_VIEW_PANSCAN,0},
	{"Re&set",MF_STRING,_VIV_MENU_VIEW_PANSCAN,VIV_ID_VIEW_PANSCAN_RESET},
	{0,MF_SEPARATOR,_VIV_MENU_VIEW,0},
	{"On &Top",MF_POPUP,_VIV_MENU_VIEW,_VIV_MENU_VIEW_ONTOP},
	{"&Always",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_VIEW_ONTOP,VIV_ID_VIEW_ONTOP_ALWAYS},
	{"&While Playing Slideshow or Animating",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_VIEW_ONTOP,VIV_ID_VIEW_ONTOP_WHILE_PLAYING_OR_ANIMATING},
	{"&Never",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_VIEW_ONTOP,VIV_ID_VIEW_ONTOP_NEVER},
	{"&Options...",MF_STRING,_VIV_MENU_VIEW,VIV_ID_VIEW_OPTIONS},
	{"&Slideshow",MF_POPUP,_VIV_MENU_ROOT,_VIV_MENU_SLIDESHOW},
	{"&Play/Pause",MF_STRING,_VIV_MENU_SLIDESHOW,VIV_ID_SLIDESHOW_PAUSE},
	{0,MF_SEPARATOR,_VIV_MENU_SLIDESHOW,0},
	{"&Rate",MF_POPUP,_VIV_MENU_SLIDESHOW,_VIV_MENU_SLIDESHOW_RATE},
	{"&Decrease Rate",MF_STRING,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_DEC},
	{"&Increase Rate",MF_STRING,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_INC},
	{0,MF_SEPARATOR,_VIV_MENU_SLIDESHOW_RATE,0},
	{"250 Milliseconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_250},
	{"500 Milliseconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_500},
	{"&1 Second",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_1000},
	{"&2 Seconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_2000},
	{"&3 Seconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_3000},
	{"&4 Seconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_4000},
	{"&5 Seconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_5000},
	{"&6 Seconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_6000},
	{"&7 Seconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_7000},
	{"&8 Seconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_8000},
	{"&9 Seconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_9000},
	{"1&0 Seconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_10000},
	{"20 Seconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_20000},
	{"30 Seconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_30000},
	{"40 Seconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_40000},
	{"50 Seconds",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_50000},
	{"1 Minute",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_60000},
	{"Custom...",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_SLIDESHOW_RATE,VIV_ID_SLIDESHOW_RATE_CUSTOM},

	{"&Animation",MF_POPUP,_VIV_MENU_ROOT,_VIV_MENU_ANIMATION},
	{"&Play/Pause",MF_STRING,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_PLAY_PAUSE},
	{0,MF_SEPARATOR,_VIV_MENU_ANIMATION,0},
	{"Jump &Forward",MF_STRING,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_JUMP_FORWARD_MEDIUM},
	{"Jump &Backward",MF_STRING,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_JUMP_BACKWARD_MEDIUM},
	{"Short Jump &Forward",MF_STRING|MF_OWNERDRAW,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_JUMP_FORWARD_SHORT},
	{"Short Jump &Backward",MF_STRING|MF_OWNERDRAW,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_JUMP_BACKWARD_SHORT},
	{"Long Jump &Forward",MF_STRING|MF_OWNERDRAW,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_JUMP_FORWARD_LONG},
	{"Long Jump &Backward",MF_STRING|MF_OWNERDRAW,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_JUMP_BACKWARD_LONG},
	{0,MF_SEPARATOR,_VIV_MENU_ANIMATION,0},
	{"F&rame Step",MF_STRING,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_FRAME_STEP},
	{"Pre&vious Frame",MF_STRING,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_FRAME_PREV},
	{"F&irst Frame",MF_STRING,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_FRAME_HOME},
	{"&Last Frame",MF_STRING,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_FRAME_END},
	{0,MF_SEPARATOR,_VIV_MENU_ANIMATION,0},
	{"&Decrease Rate",MF_STRING,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_RATE_DEC},
	{"&Increase Rate",MF_STRING,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_RATE_INC},
	{"R&eset Rate",MF_STRING,_VIV_MENU_ANIMATION,VIV_ID_ANIMATION_RATE_RESET},
	
	{"&Navigate",MF_POPUP,_VIV_MENU_ROOT,_VIV_MENU_NAVIGATE},
	{"&Next",MF_STRING,_VIV_MENU_NAVIGATE,VIV_ID_NAV_NEXT},
	{"P&revious",MF_STRING,_VIV_MENU_NAVIGATE,VIV_ID_NAV_PREV},
	{"&Home",MF_STRING,_VIV_MENU_NAVIGATE,VIV_ID_NAV_HOME},
	{"&End",MF_STRING,_VIV_MENU_NAVIGATE,VIV_ID_NAV_END},
	{0,MF_SEPARATOR,_VIV_MENU_NAVIGATE,0},
	{"S&ort",MF_POPUP,_VIV_MENU_NAVIGATE,_VIV_MENU_NAVIGATE_SORT},
	{"&Name",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_NAVIGATE_SORT,VIV_ID_NAV_SORT_NAME},
	{"Full &Path",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_NAVIGATE_SORT,VIV_ID_NAV_SORT_FULL_PATH},
	{"&Size",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_NAVIGATE_SORT,VIV_ID_NAV_SORT_SIZE},
	{"Date &Modified",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_NAVIGATE_SORT,VIV_ID_NAV_SORT_DATE_MODIFIED},
	{"Date &Created",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_NAVIGATE_SORT,VIV_ID_NAV_SORT_DATE_CREATED},
	{0,MF_SEPARATOR,_VIV_MENU_NAVIGATE_SORT,0},
	{"&Ascending",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_NAVIGATE_SORT,VIV_ID_NAV_SORT_ASCENDING},
	{"&Descending",MF_STRING|MFT_RADIOCHECK,_VIV_MENU_NAVIGATE_SORT,VIV_ID_NAV_SORT_DESCENDING},
	{"&Shuffle",MF_STRING,_VIV_MENU_NAVIGATE,VIV_ID_NAV_SHUFFLE},
	{0,MF_SEPARATOR,_VIV_MENU_NAVIGATE,0},
	{"&Jump To...",MF_STRING,_VIV_MENU_NAVIGATE,VIV_ID_NAV_JUMPTO},

	{"&Help",MF_POPUP,_VIV_MENU_ROOT,_VIV_MENU_HELP},
	{"&Help",MF_STRING,_VIV_MENU_HELP,VIV_ID_HELP_HELP},
	{0,MF_SEPARATOR,_VIV_MENU_HELP,0},
	{"Home &Page",MF_STRING,_VIV_MENU_HELP,VIV_ID_HELP_WEBSITE},
};

#define _VIV_COMMAND_COUNT	(sizeof(_viv_commands) / sizeof(_viv_command_t))

_viv_default_key_t _viv_default_keys[] =
{
	{VIV_ID_FILE_OPEN_FILE,CONFIG_KEYFLAG_CTRL | 'O'},
	{VIV_ID_FILE_OPEN_FOLDER,CONFIG_KEYFLAG_CTRL | 'B'},
	{VIV_ID_FILE_OPEN_EVERYTHING_SEARCH,CONFIG_KEYFLAG_CTRL | 'E'},
	{VIV_ID_FILE_ADD_FILE,CONFIG_KEYFLAG_CTRL | CONFIG_KEYFLAG_SHIFT | 'O'},
	{VIV_ID_FILE_ADD_FOLDER,CONFIG_KEYFLAG_CTRL | CONFIG_KEYFLAG_SHIFT | 'B'},
	{VIV_ID_FILE_ADD_EVERYTHING_SEARCH,CONFIG_KEYFLAG_CTRL | CONFIG_KEYFLAG_SHIFT | 'E'},
	{VIV_ID_FILE_OPEN_FILE_LOCATION,CONFIG_KEYFLAG_CTRL | VK_RETURN},
//	{VIV_ID_FILE_EDIT,CONFIG_KEYFLAG_CTRL | 'E'},
	{VIV_ID_FILE_PRINT,CONFIG_KEYFLAG_CTRL | 'P'},
//	{VIV_ID_FILE_SET_DESKTOP_WALLPAPER,CONFIG_KEYFLAG_CTRL | 'D'}, // this needs a confirmation dialog
	{VIV_ID_FILE_CLOSE,CONFIG_KEYFLAG_CTRL | 'W'},
	{VIV_ID_FILE_DELETE_RECYCLE,VK_DELETE},
	{VIV_ID_FILE_DELETE_PERMANENTLY,CONFIG_KEYFLAG_SHIFT | VK_DELETE},
	{VIV_ID_FILE_RENAME,VK_F2},
	{VIV_ID_FILE_EXIT,CONFIG_KEYFLAG_CTRL | 'Q'},
	{VIV_ID_EDIT_CUT,CONFIG_KEYFLAG_CTRL | 'X'},
	{VIV_ID_EDIT_COPY,CONFIG_KEYFLAG_CTRL | 'C'},
	{VIV_ID_EDIT_COPY_FILENAME,CONFIG_KEYFLAG_CTRL | CONFIG_KEYFLAG_SHIFT | 'C'},
	{VIV_ID_EDIT_PASTE,CONFIG_KEYFLAG_CTRL | 'V'},
	{VIV_ID_VIEW_PRESET_1,'1'},
	{VIV_ID_VIEW_EXIF,'A'},
	{VIV_ID_VIEW_1TO1,CONFIG_KEYFLAG_CTRL | CONFIG_KEYFLAG_ALT | '0'},
	{VIV_ID_VIEW_FULLSCREEN,CONFIG_KEYFLAG_ALT | VK_RETURN},
	{VIV_ID_VIEW_SLIDESHOW,VK_F11},
	{VIV_ID_VIEW_WINDOW_SIZE_50,CONFIG_KEYFLAG_ALT | '1'},
	{VIV_ID_VIEW_WINDOW_SIZE_100,CONFIG_KEYFLAG_ALT | '2'},
	{VIV_ID_VIEW_WINDOW_SIZE_200,CONFIG_KEYFLAG_ALT | '3'},
	{VIV_ID_VIEW_WINDOW_SIZE_AUTO_FIT,CONFIG_KEYFLAG_ALT | '4'},
	{VIV_ID_VIEW_PANSCAN_INCREASE_SIZE,VK_NUMPAD9},
	{VIV_ID_VIEW_PANSCAN_DECREASE_SIZE,VK_NUMPAD1},
	{VIV_ID_VIEW_PANSCAN_INCREASE_WIDTH,VK_NUMPAD6},
	{VIV_ID_VIEW_PANSCAN_DECREASE_WIDTH,VK_NUMPAD4},
	{VIV_ID_VIEW_PANSCAN_INCREASE_HEIGHT,VK_NUMPAD8},
	{VIV_ID_VIEW_PANSCAN_DECREASE_HEIGHT,VK_NUMPAD2},
	{VIV_ID_VIEW_PANSCAN_MOVE_UP,CONFIG_KEYFLAG_CTRL | VK_NUMPAD8},
	{VIV_ID_VIEW_PANSCAN_MOVE_DOWN,CONFIG_KEYFLAG_CTRL | VK_NUMPAD2},
	{VIV_ID_VIEW_PANSCAN_MOVE_LEFT,CONFIG_KEYFLAG_CTRL | VK_NUMPAD4},
	{VIV_ID_VIEW_PANSCAN_MOVE_RIGHT,CONFIG_KEYFLAG_CTRL | VK_NUMPAD6},
	{VIV_ID_VIEW_PANSCAN_MOVE_UP_LEFT,CONFIG_KEYFLAG_CTRL | VK_NUMPAD7},
	{VIV_ID_VIEW_PANSCAN_MOVE_UP_RIGHT,CONFIG_KEYFLAG_CTRL | VK_NUMPAD9},
	{VIV_ID_VIEW_PANSCAN_MOVE_DOWN_LEFT,CONFIG_KEYFLAG_CTRL | VK_NUMPAD1},
	{VIV_ID_VIEW_PANSCAN_MOVE_DOWN_RIGHT,CONFIG_KEYFLAG_CTRL | VK_NUMPAD3},
	{VIV_ID_VIEW_PANSCAN_MOVE_CENTER,CONFIG_KEYFLAG_CTRL | VK_NUMPAD5},
	{VIV_ID_VIEW_PANSCAN_RESET,VK_NUMPAD5},
	{VIV_ID_VIEW_ZOOM_IN,VK_OEM_PLUS},
	{VIV_ID_VIEW_ZOOM_IN,VK_ADD},
	{VIV_ID_VIEW_ZOOM_IN,CONFIG_KEYFLAG_CTRL | VK_ADD},
	{VIV_ID_VIEW_ZOOM_OUT,VK_OEM_MINUS},
	{VIV_ID_VIEW_ZOOM_OUT,VK_SUBTRACT},
	{VIV_ID_VIEW_ZOOM_OUT,CONFIG_KEYFLAG_CTRL | VK_SUBTRACT},
	{VIV_ID_VIEW_ZOOM_RESET,CONFIG_KEYFLAG_CTRL | '0'},
	{VIV_ID_VIEW_ONTOP_ALWAYS,CONFIG_KEYFLAG_CTRL | 'T'},
	{VIV_ID_VIEW_OPTIONS,'O'},
	{VIV_ID_VIEW_REFRESH,VK_F5},
	{VIV_ID_SLIDESHOW_PAUSE,'P'},
	{VIV_ID_SLIDESHOW_RATE_DEC,VK_DOWN},
	{VIV_ID_SLIDESHOW_RATE_INC,VK_UP},
	{VIV_ID_ANIMATION_PLAY_PAUSE,CONFIG_KEYFLAG_CTRL | VK_SPACE},
	{VIV_ID_ANIMATION_JUMP_FORWARD_MEDIUM,CONFIG_KEYFLAG_CTRL | VK_NEXT},
	{VIV_ID_ANIMATION_JUMP_BACKWARD_MEDIUM,CONFIG_KEYFLAG_CTRL | VK_PRIOR},
	{VIV_ID_EDIT_ROTATE_90,CONFIG_KEYFLAG_CTRL | VK_RIGHT},
	{VIV_ID_EDIT_ROTATE_270,CONFIG_KEYFLAG_CTRL | VK_LEFT},
	{VIV_ID_ANIMATION_FRAME_HOME,CONFIG_KEYFLAG_CTRL | VK_HOME},
	{VIV_ID_ANIMATION_FRAME_END,CONFIG_KEYFLAG_CTRL | VK_END},
	{VIV_ID_ANIMATION_RATE_DEC,CONFIG_KEYFLAG_CTRL | VK_DOWN},
	{VIV_ID_ANIMATION_RATE_INC,CONFIG_KEYFLAG_CTRL | VK_UP},
	{VIV_ID_ANIMATION_RATE_RESET,CONFIG_KEYFLAG_CTRL | 'R'},
	{VIV_ID_NAV_NEXT,VK_RIGHT},
	{VIV_ID_NAV_NEXT,VK_NEXT},
	{VIV_ID_NAV_PREV,VK_LEFT},
	{VIV_ID_NAV_PREV,VK_PRIOR},
	{VIV_ID_NAV_HOME,VK_HOME},
	{VIV_ID_NAV_END,VK_END},
	{VIV_ID_NAV_JUMPTO,'J'},
	{VIV_ID_HELP_HELP,VK_F1},
};

#define _VIV_DEFAULT_KEY_COUNT (sizeof(_viv_default_keys) / sizeof(_viv_default_key_t))

WORD _viv_context_menu_items[] = 
{
	VIV_ID_NAV_NEXT,
	VIV_ID_NAV_PREV,
	0,
	VIV_ID_VIEW_FULLSCREEN,
	VIV_ID_SLIDESHOW_PAUSE,
	_VIV_MENU_SLIDESHOW_RATE,
	VIV_ID_SLIDESHOW_RATE_DEC,
	VIV_ID_SLIDESHOW_RATE_INC,
	0,
	VIV_ID_SLIDESHOW_RATE_250,
	VIV_ID_SLIDESHOW_RATE_500,
	VIV_ID_SLIDESHOW_RATE_1000,
	VIV_ID_SLIDESHOW_RATE_2000,
	VIV_ID_SLIDESHOW_RATE_3000,
	VIV_ID_SLIDESHOW_RATE_4000,
	VIV_ID_SLIDESHOW_RATE_5000,
	VIV_ID_SLIDESHOW_RATE_6000,
	VIV_ID_SLIDESHOW_RATE_7000,
	VIV_ID_SLIDESHOW_RATE_8000,
	VIV_ID_SLIDESHOW_RATE_9000,
	VIV_ID_SLIDESHOW_RATE_10000,
	VIV_ID_SLIDESHOW_RATE_20000,
	VIV_ID_SLIDESHOW_RATE_30000,
	VIV_ID_SLIDESHOW_RATE_40000,
	VIV_ID_SLIDESHOW_RATE_50000,
	VIV_ID_SLIDESHOW_RATE_60000,
	VIV_ID_SLIDESHOW_RATE_CUSTOM,
	_VIV_MENU_SLIDESHOW_RATE,
	0,
	VIV_ID_VIEW_MENU,
	0,
	VIV_ID_VIEW_ALLOW_SHRINKING,
	VIV_ID_VIEW_KEEP_ASPECT_RATIO,
	VIV_ID_VIEW_FILL_WINDOW,
	VIV_ID_VIEW_1TO1,
	VIV_ID_VIEW_TOGGLE_FIT_100,
	VIV_ID_VIEW_EXIF,
//	VIV_ID_VIEW_SLIDESHOW,
	0,
	_VIV_MENU_NAVIGATE_SORT,
	VIV_ID_NAV_SORT_NAME,
	VIV_ID_NAV_SORT_FULL_PATH,
	VIV_ID_NAV_SORT_SIZE,
	VIV_ID_NAV_SORT_DATE_MODIFIED,
	VIV_ID_NAV_SORT_DATE_CREATED,
	0,
	VIV_ID_NAV_SORT_ASCENDING,
	VIV_ID_NAV_SORT_DESCENDING,
	_VIV_MENU_NAVIGATE_SORT,
	0,
	VIV_ID_FILE_OPEN_FILE_LOCATION,
	VIV_ID_FILE_SET_DESKTOP_WALLPAPER,
	VIV_ID_FILE_EDIT,
	VIV_ID_FILE_PRINT,
	VIV_ID_FILE_PREVIEW,
	0,
	VIV_ID_EDIT_ROTATE_90,
	VIV_ID_EDIT_ROTATE_270,
	0,
	VIV_ID_EDIT_CUT,
	VIV_ID_EDIT_COPY,
	VIV_ID_EDIT_COPY_IMAGE,
	VIV_ID_FILE_DELETE,
	0,
	VIV_ID_FILE_PROPERTIES,
	VIV_ID_VIEW_OPTIONS,
	0,
	VIV_ID_FILE_EXIT,
};

#define _VIV_CONEXT_MENU_ITEM_COUNT	(sizeof(_viv_context_menu_items) / sizeof(WORD))

typedef struct _viv_key_list_s
{
	config_key_t *start[_VIV_COMMAND_COUNT];
	config_key_t *last[_VIV_COMMAND_COUNT];
	
}_viv_key_list_t;

_viv_key_list_t *_viv_key_list = 0;

const char *_viv_association_extensions[] = 
{
	"bmp",
	"gif",
	"ico",
	"jpeg",
	"jpg",
	"png",
	"tif",
	"tiff",
	"webp",
};

const char *_viv_association_descriptions[] = 
{
	"Bitmap Image",
	"Animated GIF Image",
	"Icon File",
	"JPEG Image",
	"JPEG Image",
	"PNG Image",
	"TIFF Image",
	"TIFF Image",
	"WebP Image",
};

const char *_viv_association_icon_locations[] = 
{
	NULL,
	NULL,
	"%1",
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
	NULL,
};

const WORD _viv_association_dlg_item_id[] = 
{
	IDC_BMP,
	IDC_GIF,
	IDC_ICO,
	IDC_JPEG,
	IDC_JPG,
	IDC_PNG,
	IDC_TIF,
	IDC_TIFF,
	IDC_WEBP,
};

#define _VIV_ASSOCIATION_COUNT	(sizeof(_viv_association_extensions) / sizeof(const wchar_t *))

// load unicode for windows 95/98
// TODO: do this for x86 only
HMODULE LoadUnicowsProc(void);

extern FARPROC _PfnLoadUnicows = (FARPROC) &LoadUnicowsProc;

HMODULE LoadUnicowsProc(void)
{
	OSVERSIONINFOA osvi;
	
	// make sure we are win9x.
	// to prevent loading unicows.dll on NT as a securiry precausion.
	osvi.dwOSVersionInfoSize = sizeof(OSVERSIONINFOA);
	if (GetVersionExA(&osvi))
	{
		if (osvi.dwPlatformId == VER_PLATFORM_WIN32_WINDOWS)
		{
			return LoadLibraryA("unicows.dll");
		}
	}
	
	return NULL;
}

// Fit an image inside an area. This is the single place that decides how big
// a displayed image is: the UI thread uses it to paint, and the decode thread
// uses it to pre-render a prefetch at exactly the size the window will show,
// so the two can never drift apart. Pure: safe to call from the decode thread.
static void _viv_display_fit_box(int area_wide, int area_high, int image_wide, int image_high,
    int fill_window, int keep_aspect, int allow_shrink, int *prw, int *prh)
{
    int rw, rh;
    if (area_wide < 1 || area_high < 1 || image_wide < 1 || image_high < 1)
    {
        *prw = 0;
        *prh = 0;
        return;
    }

    if (keep_aspect)
    {
        if ((area_high * image_wide) / image_high < area_wide)
        {
            // tall image.
            // add image_high - 1 so when we resize the window to 50% it stretches to the screen edges correctly.
            rh = area_high;
            rw = ((area_high * (__int64)image_wide) + image_high - 1) / image_high;

            // make sure we have some width.
            if (rw <= 0)
            {
                rw = 1;
            }
        }
        else
        {
            // long image.
            // add image_wide - 1 so when we resize the window to 50% it stretches to the screen edges correctly.
            rw = area_wide;
            rh = ((area_wide * (__int64)image_high) + image_wide - 1) / image_wide;

            // make sure we have some height
            if (rh <= 0)
            {
                rh = 1;
            }
        }

        if (!fill_window)
        {
            if ((rw > image_wide) || (rh > image_high))
            {
                rw = image_wide;
                rh = image_high;
            }
        }
    }
    else
    {
        rw = area_wide;
        rh = area_high;

        if (!fill_window)
        {
            if (rw > image_wide)
            {
                rw = image_wide;
            }

            if (rh > image_high)
            {
                rh = image_high;
            }
        }
    }

    if (!allow_shrink)
    {
        if (keep_aspect)
        {
            if ((rw < image_wide) || (rh < image_high))
            {
                rw = image_wide;
                rh = image_high;
            }
        }
        else
        {
            if (rw < image_wide)
            {
                rw = image_wide;
            }

            if (rh < image_high)
            {
                rh = image_high;
            }
        }
    }

    *prw = rw;
    *prh = rh;
}

// EXIF reserves a side panel; the original viewer chrome and coordinates are retained.
static void _viv_viewport_rect(RECT *r){GetClientRect(_viv_hwnd,r);r->right-=exif_sidebar_width(_viv_hwnd);r->bottom-=_viv_get_status_high()+_viv_get_controls_high();if(r->bottom<0)r->bottom=0;}
// fyto's own theme is light/dark for the canvas, but its dialogs are always the
// native light ones. Windows would otherwise hand them the system dark frame
// (and some builds render the whole dialog dark), so opt the process into light
// before the first window or theme handle exists.
static void fyto_force_light_app_mode(void)
{
    HMODULE uxtheme;
    typedef int (WINAPI *set_preferred_app_mode_t)(int);
    set_preferred_app_mode_t set_mode;

    uxtheme = LoadLibraryW(L"uxtheme.dll");
    if (!uxtheme) return;
    set_mode = (set_preferred_app_mode_t)GetProcAddress(uxtheme,MAKEINTRESOURCEA(135));
    if (set_mode) set_mode(3); /* ForceLight */
    FreeLibrary(uxtheme);
}

// Belt and braces for the dialogs: even with the light app mode, align each
// dialog's caption with its native light background. Runs once per activation.
static void fyto_window_frame(HWND hwnd)
{
    BOOL dark = FALSE;
    /* Never read the class background: GCLP_HBRBACKGROUND is often a system
       colour pseudo brush, and GetObjectW on those returns a bogus solid colour
       (COLOR_WINDOW+1 reads back as black), which painted black frames. */
    COLORREF background = GetSysColor(COLOR_BTNFACE);
    DwmSetWindowAttribute(hwnd,20,&dark,sizeof(dark));
    DwmSetWindowAttribute(hwnd,19,&dark,sizeof(dark));
    DwmSetWindowAttribute(hwnd,35,&background,sizeof(background));
}
static void fyto_window_frame_color(HWND hwnd,COLORREF background)
{
    BOOL dark=(GetRValue(background)*299+GetGValue(background)*587+GetBValue(background)*114)<140000;
    DwmSetWindowAttribute(hwnd,20,&dark,sizeof(dark));
    DwmSetWindowAttribute(hwnd,19,&dark,sizeof(dark));
    DwmSetWindowAttribute(hwnd,35,&background,sizeof(background));
}

static LRESULT CALLBACK fyto_frame_hook(int code,WPARAM wparam,LPARAM lparam)
{
    if (code==HCBT_ACTIVATE && wparam)
    {
        HWND hwnd=(HWND)wparam;
        if (hwnd!=_viv_hwnd && (GetWindowLongW(hwnd,GWL_STYLE)&WS_CAPTION))
            fyto_window_frame(hwnd);
    }
    return CallNextHookEx(NULL,code,wparam,lparam);
}
static HHOOK fyto_frame_hook_handle;
static void fyto_frame_hook_install(void)
{
    if (!fyto_frame_hook_handle)
        fyto_frame_hook_handle=SetWindowsHookExW(WH_CBT,fyto_frame_hook,NULL,GetCurrentThreadId());
}

// Menu colours are applied once per menu handle (after the menu exists) and
// again only when the theme colour changes. Never while a popup is opening.
// The owner-draw code below reuses these cached brushes so painting allocates
// nothing.
static HBRUSH fyto_menu_brush;
static HBRUSH fyto_menu_selected_brush;
static HMENU fyto_menu_themed;
static COLORREF fyto_menu_background;
static COLORREF fyto_menu_selected_background;

static void _viv_apply_menu_theme(void);
static void _viv_apply_menu_theme(void)
{
    MENUINFO info;
    COLORREF color,selected;
    HBRUSH brush,selected_brush,old_brush,old_selected;
    BOOL recolour;

    color=_viv_exif_background();
    selected=color;
    recolour=(!fyto_menu_brush || fyto_menu_background!=color);
    brush=0;
    selected_brush=0;
    if (recolour)
    {
        selected=ui_mix(color,14);
        brush=CreateSolidBrush(color);
        selected_brush=CreateSolidBrush(selected);
        if (!brush || !selected_brush)
        {
            if (brush)DeleteObject(brush);
            if (selected_brush)DeleteObject(selected_brush);
            return;
        }
    }
    if (_viv_hmenu && (recolour || fyto_menu_themed!=_viv_hmenu))
    {
        ZeroMemory(&info,sizeof(info));
        info.cbSize=sizeof(info);
        info.fMask=MIM_BACKGROUND|MIM_APPLYTOSUBMENUS;
        info.hbrBack=recolour?brush:fyto_menu_brush;
        SetMenuInfo(_viv_hmenu,&info);
        fyto_menu_themed=_viv_hmenu;
    }
    if (recolour)
    {
        /* Only now is the old brush unreferenced by the menu (or there is no
           menu yet), so it is safe to delete it. */
        old_brush=fyto_menu_brush;
        old_selected=fyto_menu_selected_brush;
        fyto_menu_brush=brush;
        fyto_menu_selected_brush=selected_brush;
        fyto_menu_background=color;
        fyto_menu_selected_background=selected;
        if (old_brush)DeleteObject(old_brush);
        if (old_selected)DeleteObject(old_selected);
    }
}

// Applying a theme is a one-shot operation: it swaps colours, re-themes the menu
// and forces a whole-window frame redraw. That redraw costs a full paint of the
// current image, so it must only ever happen at startup, when the user changes
// the theme, or when the menu is rebuilt - never while browsing images. Keep the
// theme that was last applied to the window and make repeat calls a no-op:
// every call site (init, first frame, settings) stays correct, and no future
// caller can turn this into a per-image repaint.
static void _viv_apply_theme(void)
{
    static int applied_theme = -1;
    COLORREF c=config_theme?RGB(243,243,243):RGB(38,38,38);
    config_windowed_background_color_r=GetRValue(c);
    config_windowed_background_color_g=GetGValue(c);
    config_windowed_background_color_b=GetBValue(c);
    config_fullscreen_background_color_r=GetRValue(c);
    config_fullscreen_background_color_g=GetGValue(c);
    config_fullscreen_background_color_b=GetBValue(c);
    _viv_apply_menu_theme();
    /* Our title row lives in the non-client area, which Windows caches: without
       an explicit frame redraw the window keeps the previous colour until some
       unrelated event (a screenshot, a resize) forces the frame out again. */
    if (_viv_hwnd && applied_theme!=(int)config_theme)
    {
        applied_theme=(int)config_theme;
        SetWindowPos(_viv_hwnd,NULL,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_FRAMECHANGED);
        RedrawWindow(_viv_hwnd,NULL,NULL,RDW_INVALIDATE|RDW_FRAME|RDW_UPDATENOW|RDW_ALLCHILDREN);
    }
}
static COLORREF _viv_exif_background(void){return _viv_is_fullscreen?RGB(config_fullscreen_background_color_r,config_fullscreen_background_color_g,config_fullscreen_background_color_b):RGB(config_windowed_background_color_r,config_windowed_background_color_g,config_windowed_background_color_b);}
#include "fyto_brand.h"
#include "fyto_update.h"
#include "menu_font.h"
#include "paint_buffer.h"
static fyto_paint_buffer_t _viv_client_buffer;
static const wchar_t *_viv_presented_path(void)
{
    return _viv_frame_fd ? _viv_frame_fd->cFileName : L"";
}
#include "titlebar.h"
#include "viewer_geometry.h"
// Mirrors the guards around _viv_fit_image_window() at the end of
// _viv_start_first_frame(): will the window be refitted to the image when it is
// shown? If not, the current viewport is the right basis.
static BOOL _viv_window_fits_image(void)
{
    if (!_viv_hwnd || fyto_formats_window) return FALSE;
    if (_viv_is_fullscreen || IsZoomed(_viv_hwnd) || IsIconic(_viv_hwnd)) return FALSE;
    if (_viv_in_sizemove || _viv_changing_frame) return FALSE;
    if (_viv_window_arranged(_viv_hwnd)) return FALSE;
    if (_viv_zoom_pos || _viv_1to1 || _viv_doing == _VIV_DOING_1TO1SCROLL) return FALSE;
    return TRUE;
}

// Capture the geometry the window will use for the image being prefetched.
// UI thread only.
static void _viv_get_display_env(_viv_display_env_t *env)
{
    MONITORINFO mi;
    HMONITOR monitor;
    ZeroMemory(env, sizeof(*env));
    env->auto_fit = _viv_window_fits_image();
    env->chrome_high = title_height() + _viv_get_status_high();
    env->show_exif = config_show_exif != 0;
    env->sidebar_limit = MulDiv(340, os_logical_high, 96);
    env->fill_window = _viv_is_fullscreen ? config_fullscreen_fill_window : config_fill_window;
    env->keep_aspect = config_keep_aspect_ratio != 0;
    env->allow_shrink = config_allow_shrinking != 0;
    if (env->auto_fit)
    {
        monitor = MonitorFromWindow(_viv_hwnd, MONITOR_DEFAULTTONEAREST);
        mi.cbSize = sizeof(mi);
        if (GetMonitorInfo(monitor, &mi))
        {
            env->area_wide = mi.rcWork.right - mi.rcWork.left;
            env->area_high = mi.rcWork.bottom - mi.rcWork.top;
        }
        env->edge = _viv_user_sized_window ? _viv_manual_long_edge : FYTO_DEFAULT_LONG_EDGE;
        if (!env->edge) env->edge = FYTO_DEFAULT_LONG_EDGE;
        if (env->area_wide < 8 || env->area_high < 8) env->auto_fit = FALSE;
    }
    if (!env->auto_fit)
    {
        RECT rect;
        _viv_viewport_rect(&rect);
        env->area_wide = rect.right - rect.left;
        env->area_high = rect.bottom - rect.top;
        env->edge = 0;
    }
}

// The size the window will paint an image of this size at, in this geometry.
// Pure: also used by the decode thread. Does not clamp to the image size.
static BOOL _viv_display_target_in_env(const _viv_display_env_t *env, int image_wide, int image_high,
    int *pw, int *ph)
{
    if (!env || image_wide < 1 || image_high < 1) return FALSE;
    if (env->area_wide < 8 || env->area_high < 8) return FALSE;
    if (env->auto_fit)
    {
        fyto_image_fit_t fit;
        if (!fyto_long_edge_fit(env->area_wide, env->area_high, image_wide, image_high,
            env->chrome_high, env->show_exif, env->sidebar_limit, env->edge, &fit)) return FALSE;
        *pw = fit.image_width;
        *ph = fit.image_height;
        if (!env->fill_window)
        {
            if (*pw > image_wide) *pw = image_wide;
            if (*ph > image_high) *ph = image_high;
        }
    }
    else
    {
        _viv_display_fit_box(env->area_wide, env->area_high, image_wide, image_high,
            env->fill_window, env->keep_aspect, env->allow_shrink, pw, ph);
    }
    return *pw > 0 && *ph > 0;
}

// Ask for full resolution when the view needs it. A display prefetch only
// holds a window-sized bitmap; 1:1 paints the source pixels.
static void _viv_request_full_resolution(void)
{
    WIN32_FIND_DATA file;
    if (!_viv_preview.hbitmap || _viv_frames || _viv_active_load) return;
    if (!*_viv_frame_fd->cFileName) return;
    if (_viv_preview.wide >= (UINT)_viv_image_wide &&
        _viv_preview.high >= (UINT)_viv_image_high) return;
    file = *_viv_frame_fd;
    _viv_open(&file, 0);
}

// TRUE when a preview bitmap is exactly the size the window paints an image of
// preview->image_wide x preview->image_high at. Such a preview is the finished
// picture for the current view: do not scale it and do not replace it with a
// full frame. A prefetch built for another window geometry is rejected here.
// UI thread only.
static BOOL _viv_preview_matches_fit(const _viv_preview_t *preview)
{
    _viv_display_env_t env;
    int w, h;

    if (!preview || !preview->hbitmap || !preview->image_wide || !preview->image_high) return FALSE;
    if (_viv_1to1 || _viv_doing == _VIV_DOING_1TO1SCROLL || _viv_zoom_pos || _viv_explicit_fit) return FALSE;
    _viv_get_display_env(&env);
    if (!_viv_display_target_in_env(&env, (int)preview->image_wide, (int)preview->image_high, &w, &h))
        return FALSE;
    return w == (int)preview->wide && h == (int)preview->high;
}


#include "window_behavior.h"
#include "primary_display.h"
#include "hover_presentation.h"
#include "hover_controls.h"
#include "footer_icons.h"
#include "footer_layout.h"
#include "transparency_background.h"
static void _viv_update_title(void)
{
    const wchar_t *filename = string_get_filename_part(_viv_presented_path());
    wchar_t shown[STRING_SIZE] = {0};
    GetWindowTextW(_viv_hwnd, shown, ARRAYSIZE(shown));
    if (wcscmp(shown, filename)) SetWindowTextW(_viv_hwnd, filename);
}

static void _viv_update_exif(void)
{
    exif_set_background(_viv_exif_background());
    exif_sync(_viv_hwnd, _viv_presented_path(), 0);
    exif_layout(_viv_hwnd, 0, _viv_get_status_high() + _viv_get_controls_high());
}

// Painting a 24 MP frame at fit size means a HALFTONE StretchBlt, which costs// about 13 ms of GDI dithering on every paint. Browsing repaints the same image
// at the same size repeatedly - coming back to a seen image, and repainting
// once the full frame replaces the quarter-scale preview - so keep the scaled
// result for the most recent images and paint those with a plain BitBlt
// (about 0.3 ms). The dither pattern is anchored to the image origin, exactly
// like the direct StretchBlt path, so the pixels are identical.
#define FYTO_RENDER_SLOTS 16
#define FYTO_RENDER_MAX_PIXELS (4u * 1024u * 1024u)

typedef struct _viv_render_slot_s
{
    wchar_t name[STRING_SIZE];
    int frame;
    /* Identity of the file this bitmap was rendered from. A path alone is not
       a cache key: the same name is a different image once the file is edited,
       replaced or re-exported, and handing back the old pixels under the new
       file's name is exactly the bug this guards against. */
    DWORD size_high, size_low;
    FILETIME write_time;
    int wide, high;
    int image_wide, image_high;
    int source_wide;
    HBITMAP hbitmap;
    DWORD used;
} _viv_render_slot_t;

static _viv_render_slot_t _viv_render_slots[FYTO_RENDER_SLOTS];
static DWORD _viv_render_stamp;

static BOOL _viv_render_same_file(const _viv_render_slot_t *slot, const WIN32_FIND_DATA *file)
{
    return slot->size_high == file->nFileSizeHigh &&
        slot->size_low == file->nFileSizeLow &&
        CompareFileTime(&slot->write_time, &file->ftLastWriteTime) == 0;
}

static HBITMAP _viv_copy_bitmap(HBITMAP source, int wide, int high)
{
    HDC screen, src, dst;
    HBITMAP copy;
    HGDIOBJ previous_src, previous_dst;
    if (!source || wide < 1 || high < 1) return NULL;
    screen = GetDC(NULL);
    if (!screen) return NULL;
    src = CreateCompatibleDC(screen);
    dst = CreateCompatibleDC(screen);
    copy = fyto_image_dib(wide, high, 32, NULL);
    if (src && dst && copy)
    {
        BOOL copied;
        previous_src = SelectObject(src, source);
        previous_dst = SelectObject(dst, copy);
        copied = previous_src && previous_dst &&
            BitBlt(dst, 0, 0, wide, high, src, 0, 0, SRCCOPY);
        /* Restore the DC before deleting: a bitmap that is still selected into
           a DC cannot be deleted and would leak. */
        if (previous_src) SelectObject(src, previous_src);
        if (previous_dst) SelectObject(dst, previous_dst);
        if (!copied)
        {
            DeleteObject(copy);
            copy = NULL;
        }
    }
    else if (copy)
    {
        DeleteObject(copy);
        copy = NULL;
    }
    if (src) DeleteDC(src);
    if (dst) DeleteDC(dst);
    ReleaseDC(NULL, screen);
    return copy;
}

static _viv_render_slot_t *_viv_render_find(const wchar_t *name, const WIN32_FIND_DATA *file,
    int frame, int wide, int high)
{
    int i;
    for (i = 0; i < FYTO_RENDER_SLOTS; i++)
    {
        _viv_render_slot_t *slot = &_viv_render_slots[i];
        if (slot->hbitmap && slot->frame == frame && slot->wide == wide &&
            slot->high == high && _viv_render_same_file(slot, file) &&
            wcscmp(slot->name, name) == 0)
        {
            slot->used = ++_viv_render_stamp;
            return slot;
        }
    }
    return NULL;
}

static _viv_render_slot_t *_viv_render_reserve(const wchar_t *name, const WIN32_FIND_DATA *file,
    int frame, int wide, int high)
{
    int i, free_slot = -1;
    _viv_render_slot_t *victim = NULL;
    DWORD oldest = 0xffffffffu;
    for (i = 0; i < FYTO_RENDER_SLOTS; i++)
    {
        _viv_render_slot_t *slot = &_viv_render_slots[i];
        if (!slot->hbitmap)
        {
            if (free_slot < 0) free_slot = i;
        }
        else if (slot->used < oldest)
        {
            oldest = slot->used;
            victim = slot;
        }
    }
    if (free_slot < 0)
    {
        if (!victim) return NULL;
        DeleteObject(victim->hbitmap);
        victim->hbitmap = NULL;
        free_slot = (int)(victim - _viv_render_slots);
    }
    victim = &_viv_render_slots[free_slot];
    string_copy(victim->name, name);
    victim->frame = frame;
    victim->size_high = file->nFileSizeHigh;
    victim->size_low = file->nFileSizeLow;
    victim->write_time = file->ftLastWriteTime;
    victim->wide = wide;
    victim->high = high;
    victim->image_wide = _viv_image_wide;
    victim->image_high = _viv_image_high;
    victim->source_wide = 0;
    victim->used = ++_viv_render_stamp;
    return victim;
}

// Hand out a copy of a displayed image so returning to one of the last images
// paints at once instead of reading and decoding the file again. Only the same
// file (path + size + write time) and the first frame qualify: a recycled path
// must never hand back another image's pixels.
static BOOL _viv_render_restore(const WIN32_FIND_DATA *file, _viv_preview_t *preview)
{
    int i;
    for (i = 0; i < FYTO_RENDER_SLOTS; i++)
    {
        _viv_render_slot_t *slot = &_viv_render_slots[i];
        HBITMAP copy;
        if (!slot->hbitmap || slot->frame != 0) continue;
        if (!_viv_render_same_file(slot, file)) continue;
        if (wcscmp(slot->name, file->cFileName) != 0) continue;
        copy = _viv_copy_bitmap(slot->hbitmap, slot->wide, slot->high);
        if (!copy) return FALSE;
        preview->hbitmap = copy;
        preview->wide = slot->wide;
        preview->high = slot->high;
        preview->image_wide = slot->image_wide;
        preview->image_high = slot->image_high;
        preview->defer_detail = TRUE;
        slot->used = ++_viv_render_stamp;
        return TRUE;
    }
    return FALSE;
}

static void _viv_render_cache_clear(void)
{
    int i;
    for (i = 0; i < FYTO_RENDER_SLOTS; i++)
    {
        if (_viv_render_slots[i].hbitmap)
        {
            DeleteObject(_viv_render_slots[i].hbitmap);
            _viv_render_slots[i].hbitmap = NULL;
        }
    }
}

// Averaging box downscale between two DIBs. GDI's HALFTONE StretchBlt costs
// about 16 ms for a 1500x1000 -> 1080x720 step, and it runs on the UI thread
// in the middle of a scroll; averaging the source box is several times faster
// and does not dither, so the picture the user sees does not change.
static BOOL _viv_box_scale(HBITMAP source, int src_wide, int src_high,
    HBITMAP dest, int dst_wide, int dst_high, BOOL s_topdown)
{
    DIBSECTION s, d;
    const BYTE *sp;
    BYTE *dp;
    int y, sbpp, sstride, dstride, s_high;
    int *map_x = NULL, *map_y = NULL;
    UINT inv_table[65];
    BOOL ok = FALSE;

    if (!source || !dest || dst_wide < 1 || dst_high < 1 ||
        src_wide < dst_wide || src_high < dst_high) return FALSE;
    if (GetObject(source, sizeof(s), &s) != sizeof(s) ||
        GetObject(dest, sizeof(d), &d) != sizeof(d)) return FALSE;
    if (!s.dsBm.bmBits || !d.dsBm.bmBits ||
        s.dsBmih.biCompression != BI_RGB || d.dsBmih.biCompression != BI_RGB) return FALSE;
    sbpp = s.dsBm.bmBitsPixel;
    if ((sbpp != 32 && sbpp != 24) || d.dsBm.bmBitsPixel != 32) return FALSE;

    /* Pixel-boundary tables and reciprocals: a division per destination pixel
       made this slower than the GDI call it replaces. */
    map_x = (int *)mem_alloc(sizeof(int) * (size_t)(dst_wide + 1));
    map_y = (int *)mem_alloc(sizeof(int) * (size_t)(dst_high + 1));
    if (!map_x || !map_y) goto done;
    {
        int pos = 0, rem = 0, i;
        for (i = 0; i <= dst_wide; i++)
        {
            map_x[i] = pos;
            rem += src_wide;
            pos += rem / dst_wide;
            rem %= dst_wide;
        }
        pos = 0; rem = 0;
        for (i = 0; i <= dst_high; i++)
        {
            map_y[i] = pos;
            rem += src_high;
            pos += rem / dst_high;
            rem %= dst_high;
        }
    }
    for (y = 0; y < 65; y++) inv_table[y] = y ? 65536u / (UINT)y : 0;

    sstride = s.dsBm.bmWidthBytes;
    dstride = d.dsBm.bmWidthBytes;
    s_high = s.dsBm.bmHeight;
    /* GetObject normalizes DIB height; row order belongs to the owner. */
    GdiFlush();
    sp = (const BYTE *)s.dsBm.bmBits;
    dp = (BYTE *)d.dsBm.bmBits;

    for (y = 0; y < dst_high; y++)
    {
        int sy0 = map_y[y];
        int sy1 = map_y[y + 1];
        DWORD *drow = (DWORD *)(dp + (SIZE_T)y * dstride);
        int x;
        if (sy1 <= sy0) sy1 = sy0 + 1;
        for (x = 0; x < dst_wide; x++)
        {
            int sx0 = map_x[x];
            int sx1 = map_x[x + 1];
            UINT r = 0, g = 0, b = 0, n = 0, inv;
            int sy;
            if (sx1 <= sx0) sx1 = sx0 + 1;
            for (sy = sy0; sy < sy1; sy++)
            {
                int row = s_topdown ? sy : (s_high - 1 - sy);
                const BYTE *p = sp + (SIZE_T)row * sstride + (SIZE_T)sx0 * (sbpp >> 3);
                int count = sx1 - sx0;
                if (sbpp == 32)
                    while (count-- > 0) { b += p[0]; g += p[1]; r += p[2]; p += 4; }
                else
                    while (count-- > 0) { b += p[0]; g += p[1]; r += p[2]; p += 3; }
                n += (UINT)(sx1 - sx0);
            }
            inv = n < 65 ? inv_table[n] : 65536u / n;
            drow[x] = ((((r * inv) >> 16) & 0xff) << 16) |
                      ((((g * inv) >> 16) & 0xff) << 8) |
                       (((b * inv) >> 16) & 0xff);
        }
    }
    ok = TRUE;
done:
    if (map_x) mem_free(map_x);
    if (map_y) mem_free(map_y);
    return ok;
}

// Returns TRUE when the image has been drawn. On a miss the scaled bitmap is
// rendered once into the cache and then blitted, so the first paint costs the
// same as before and every later paint of that image is a BitBlt. A cached
// bitmap built from a smaller source is replaced as soon as a bigger source
// (the full frame) is available.
static BOOL _viv_render_paint(HDC dst, HDC src, int mip_wide, int mip_high,
    int x, int y, int wide, int high, BOOL allow_build)
{
    _viv_render_slot_t *slot;
    const wchar_t *name = _viv_presented_path();
    const WIN32_FIND_DATA *file;
    HDC mem_dc;
    HGDIOBJ previous;
    BOOL painted = FALSE;

    if (!*name || wide < 8 || high < 8) return FALSE;
    if ((UINT64)wide * high > FYTO_RENDER_MAX_PIXELS) return FALSE;
    file = _viv_frame_fd;

    slot = _viv_render_find(name, file, _viv_frame_position, wide, high);
    if (slot && mip_wide > slot->source_wide && mip_wide >= wide)
    {
        DeleteObject(slot->hbitmap);
        slot->hbitmap = NULL;
        slot = NULL;
    }
    if (!slot)
    {
        int previous_mode;
        if (!allow_build) return FALSE;
        slot = _viv_render_reserve(name, file, _viv_frame_position, wide, high);
        if (!slot) return FALSE;
        /* Render slots are charged to the same global budget as the frame
           caches: when it is full, painting directly is cheaper than evicting
           an image the user is about to look at. */
        if (!_viv_cache_reserve((UINT64)wide * high * 4)) return FALSE;
        slot->hbitmap = fyto_image_dib(wide, high, 32, NULL);
        if (!slot->hbitmap) return FALSE;
        mem_dc = CreateCompatibleDC(dst);
        if (!mem_dc) return FALSE;
        previous = SelectObject(mem_dc, slot->hbitmap);
        if (previous)
        {
            BOOL ok;
            slot->source_wide = mip_wide;
            if (mip_wide == wide && mip_high == high)
                ok = BitBlt(mem_dc, 0, 0, wide, high, src, 0, 0, SRCCOPY) != 0;
            else if (mip_wide >= wide && mip_high >= high)
            {
                /* Averaging is faster than GDI's dithered stretch and keeps the
                   UI responsive while the user scrolls. */
                ok = _viv_box_scale((HBITMAP)GetCurrentObject(src, OBJ_BITMAP),
                    mip_wide, mip_high, slot->hbitmap, wide, high,
                    !_viv_frames || !_viv_frame_count ||
                    (HBITMAP)GetCurrentObject(src,OBJ_BITMAP)!=_viv_frames[_viv_frame_position].hbitmap ||
                    _viv_frames[_viv_frame_position].top_down);
                if (!ok)
                {
                    previous_mode = SetStretchBltMode(mem_dc, HALFTONE);
                    SetBrushOrgEx(mem_dc, 0, 0, NULL);
                    ok = StretchBlt(mem_dc, 0, 0, wide, high, src, 0, 0, mip_wide, mip_high, SRCCOPY) != 0;
                    SetStretchBltMode(mem_dc, previous_mode);
                }
            }
            else
            {
                previous_mode = SetStretchBltMode(mem_dc, COLORONCOLOR);
                ok = StretchBlt(mem_dc, 0, 0, wide, high, src, 0, 0, mip_wide, mip_high, SRCCOPY) != 0;
                SetStretchBltMode(mem_dc, previous_mode);
            }
            SelectObject(mem_dc, previous);
            if (!ok)
            {
                DeleteDC(mem_dc);
                DeleteObject(slot->hbitmap);
                slot->hbitmap = NULL;
                return FALSE;
            }
        }
        DeleteDC(mem_dc);
        if (!slot->hbitmap) return FALSE;
    }

    mem_dc = CreateCompatibleDC(dst);
    if (!mem_dc) return FALSE;
    previous = SelectObject(mem_dc, slot->hbitmap);
    if (previous)
    {
        painted = BitBlt(dst, x, y, wide, high, mem_dc, 0, 0, SRCCOPY) != 0;
        SelectObject(mem_dc, previous);
    }
    DeleteDC(mem_dc);
    return painted;
}

static void _viv_mipmap_free(_viv_mipmap_t *mipmap)
{
	DeleteObject(mipmap->hbitmap);
	
	if (mipmap->mipmap)
	{
		_viv_mipmap_free(mipmap->mipmap);
	}
	
	mem_free(mipmap);
}

// clearing is really slow.
// delay this until after the new image is shown.
// we add the clear to a queue which is cleared with _viv_process_pending_clear.
// _viv_process_pending_clear should be called after the new frame is shown.
// Bytes a decoded neighbour may occupy: the full frame plus its mipmap chain,
// 4 bytes per pixel. The old 3 MP pixel cap was smaller than any modern photo,
// so _viv_cache_image_fits() rejected every image above 3 MP and both
// "preload next" and "cache last" silently did nothing; every navigation then
// paid a cold decode. 224 MB holds a 24 MP chain (32 M pixels, 128 MB).
#define FYTO_NEIGHBOR_BYTES (32ull * 1024 * 1024)
// Preview pixels kept for an image that is too large to cache whole.
#define FYTO_NEIGHBOR_PIXELS (3ull * 1024 * 1024)

// What ALL the caches together may hold. The per-neighbour cap above was the
// only budget there was, and it was applied independently to every cache: the
// displayed frame, the cached neighbour, the last image, the 8 recent previews
// and the 16 render slots each passed their own gate, so 24 MP photos could
// reach ~736 MB (3x128 MB of frames plus 96 MB of previews plus 256 MB of
// render slots) while the comment claimed 224 MB. Everything is charged to this
// one number now and the cheapest entry is evicted when it is exceeded.
#define FYTO_CACHE_TOTAL_BYTES (384ull * 1024 * 1024)
#define FYTO_RECENT_PREVIEW_BYTES (128ull * 1024 * 1024)

// Pixels of one frame plus its whole mipmap chain: each halving costs a quarter
// of the level above, so the chain is about 4/3 of the frame. Pure: safe to
// call from the decode thread.
static UINT64 _viv_frame_chain_bytes(UINT wide, UINT high, UINT frames)
{
    UINT64 pixels = 0;
    if (!wide || !high || !frames) return 0;
    for (;;)
    {
        pixels += (UINT64)wide * high;
        if (wide == 1 && high == 1) break;
        wide = wide / 2 + (wide & 1);
        high = high / 2 + (high & 1);
    }
    return pixels * 4 * frames;
}

// Pure predicate: does one decoded neighbour fit its own cap? Called from the
// decode thread, so it must not touch any cache state.
static BOOL _viv_cache_image_fits(UINT wide, UINT high, UINT frames)
{
    if (!wide || !high || !frames) return FALSE;
    return _viv_frame_chain_bytes(wide, high, frames) <= FYTO_NEIGHBOR_BYTES;
}

// Everything the caches currently keep alive, in bytes. Approximation: mipmap
// chains are charged at 4/3 of the frame even when only part was built, which
// errs on the safe side. UI thread only.
static UINT64 _viv_render_slot_bytes(const _viv_render_slot_t *slot)
{
    if (!slot->hbitmap || slot->wide < 1 || slot->high < 1) return 0;
    return (UINT64)slot->wide * slot->high * 4;
}

static UINT64 _viv_cache_footprint(void)
{
    UINT64 total = 0;
    int i;
    for (i = 0; i < FYTO_RENDER_SLOTS; i++)
        total += _viv_render_slot_bytes(&_viv_render_slots[i]);
    for (i = 0; i < ARRAYSIZE(_viv_recent_previews); i++)
    {
        if (_viv_recent_previews[i].image.hbitmap)
            total += (UINT64)_viv_recent_previews[i].image.wide * _viv_recent_previews[i].image.high * 4;
    }
    if (_viv_preview.hbitmap)
        total += (UINT64)_viv_preview.wide * _viv_preview.high * 4;
    if (_viv_preload_preview.hbitmap)
        total += (UINT64)_viv_preload_preview.wide * _viv_preload_preview.high * 4;
    total += _viv_frame_chain_bytes(_viv_image_wide, _viv_image_high, _viv_frame_loaded_count);
    total += _viv_frame_chain_bytes(_viv_last_image_wide, _viv_last_image_high, _viv_last_frame_count);
    total += _viv_frame_chain_bytes(_viv_preload_image_wide, _viv_preload_image_high, _viv_preload_frame_loaded_count);
    return total;
}

// Give up the cheapest thing we hold: an unused render slot, then a recent
// preview, then (when `allow_frames`) the cached neighbour/last image. The
// displayed image and the displayed preview are never touched. UI thread only.
static BOOL _viv_cache_evict_one(BOOL allow_frames)
{
    int i, victim = -1;
    DWORD oldest = 0xffffffffu;
    for (i = 0; i < FYTO_RENDER_SLOTS; i++)
    {
        if (_viv_render_slots[i].hbitmap && _viv_render_slots[i].used < oldest)
        {
            oldest = _viv_render_slots[i].used;
            victim = i;
        }
    }
    if (victim >= 0)
    {
        DeleteObject(_viv_render_slots[victim].hbitmap);
        _viv_render_slots[victim].hbitmap = NULL;
        return TRUE;
    }
    for (i = 0; i < ARRAYSIZE(_viv_recent_previews); i++)
    {
        if (_viv_recent_previews[i].image.hbitmap)
        {
            DeleteObject(_viv_recent_previews[i].image.hbitmap);
            _viv_recent_previews[i].image.hbitmap = NULL;
            return TRUE;
        }
    }
    if (!allow_frames) return FALSE;
    if (_viv_last_frames)
    {
        _viv_clear_frames(_viv_last_frames, _viv_last_frame_count);
        _viv_last_frames = NULL;
        _viv_last_frame_count = 0;
        return TRUE;
    }
    if (_viv_preload_frames)
    {
        _viv_clear_preload_frames();
        return TRUE;
    }
    return FALSE;
}

// Make room for `need` more bytes. FALSE when the caches are already down to
// what is on screen. UI thread only.
static BOOL _viv_cache_reserve(UINT64 need)
{
    while (_viv_cache_footprint() + need > FYTO_CACHE_TOTAL_BYTES)
    {
        if (!_viv_cache_evict_one(TRUE)) return FALSE;
    }
    return TRUE;
}

static void _viv_clear_preview(void)
{
    if (_viv_preview.defer_detail)
    {
        _viv_preview.defer_detail = FALSE;
    }
    if (_viv_preview.hbitmap)
    {
        DeleteObject(_viv_preview.hbitmap);
        _viv_preview.hbitmap = NULL;
    }
}

static void _viv_clear(void)
{
    _viv_clear_preview();
	_viv_pending_clear_frames = _viv_frames;
	_viv_pending_clear_frame_loaded_count = _viv_frame_loaded_count;
	_viv_frames = NULL;
	_viv_frame_fd->cFileName[0] = 0;

	_viv_timer_stop();	

	_viv_frame_position = 0;
	_viv_frame_looped = 0;
	_viv_is_slideshow_timeup = 0;
	_viv_frame_count = 0;
	_viv_frame_loaded_count = 0;
	_viv_zoom_pos = 0;
	_viv_view_x = 0;
	_viv_view_y = 0;
	_viv_view_ix = 0.0;
	_viv_view_iy = 0.0;
	_viv_1to1 = 0;
	_viv_have_old_zoom = 0;
	_viv_image_wide = 0;
	_viv_image_high = 0;
	_viv_animation_play = 1;
}

static void _viv_clear_frames(_viv_frame_t *frames,int loaded_count)
{
	int i;
	
	for(i=0;i<loaded_count;i++)		
	{
		if (frames[i].hbitmap)
		{
			DeleteObject(frames[i].hbitmap);
		}
		
		if (frames[i].mipmap)
		{
			_viv_mipmap_free(frames[i].mipmap);
		}
	}
	
	mem_free(frames);
}

static void _viv_process_pending_clear(void)
{
	if (_viv_pending_clear_frames)
	{
		_viv_clear_frames(_viv_pending_clear_frames,_viv_pending_clear_frame_loaded_count);
		
		_viv_pending_clear_frames = NULL;
	}

	_viv_pending_clear_frame_loaded_count = 0;
}

static LONG _viv_load_stop_state(_viv_load_job_t *job)
{
    return InterlockedCompareExchange(&job->stop, 0, 0);
}

static BOOL _viv_loading_in_background(_viv_load_job_t *job)
{
    return job->prefetch && !InterlockedCompareExchange(&job->promoted, 0, 0);
}

static BOOL _viv_load_discarded(void *context)
{
    return _viv_load_stop_state(context) == _VIV_LOAD_DISCARD;
}

static void _viv_cancel_thread_io(HANDLE thread)
{
    typedef BOOL (WINAPI *cancel_io_t)(HANDLE);
    static cancel_io_t cancel_io;
    static BOOL initialized;
    if (!initialized)
    {
        cancel_io = (cancel_io_t)GetProcAddress(GetModuleHandleW(L"kernel32.dll"), "CancelSynchronousIo");
        initialized = TRUE;
    }
    if (cancel_io && thread) cancel_io(thread);
}

static void _viv_cancel_load(BOOL keep_first)
{
    _viv_load_image_allow_draw = keep_first;
    _viv_load_image_terminate = 1;
    if (_viv_active_load)
    {
        InterlockedExchange(&_viv_active_load->stop, keep_first ? _VIV_LOAD_KEEP_FIRST : _VIV_LOAD_DISCARD);
        if (!keep_first) _viv_cancel_thread_io(_viv_active_load->thread);
    }
}

static void _viv_release_load(_viv_load_job_t *job)
{
    if (job->thread) CloseHandle(job->thread);
    mem_free(job->filename);
    mem_free(job);
}

static void _viv_show_preview(_viv_preview_t *preview, const WIN32_FIND_DATA *file)
{
    viv_copy_current_image_to_last_image();
    _viv_clear();
    _viv_preview = *preview;
    preview->hbitmap = NULL;
    /* Fit-view previews stay authoritative until an operation requests original pixels. */
    _viv_image_wide = _viv_preview.image_wide;
    _viv_image_high = _viv_preview.image_high;
    os_copy_memory(_viv_frame_fd, file, sizeof(WIN32_FIND_DATA));
    _viv_start_first_frame();
    _viv_process_pending_clear();
    _viv_schedule_directory_scan();
}

static void _viv_clear_loading_preload(void)
{
	if (_viv_load_image_thread)
	{
		if (_viv_load_is_preload)
		{
			_viv_cancel_load(FALSE);
		}
	}
}

static void _viv_clear_preload_frames(void)
{
    if (_viv_preload_preview.hbitmap)
    {
        DeleteObject(_viv_preload_preview.hbitmap);
        _viv_preload_preview.hbitmap = NULL;
    }
	if (_viv_preload_frames)
	{
		_viv_clear_frames(_viv_preload_frames,_viv_preload_frame_loaded_count);
		
		_viv_preload_frames = NULL;
	}

	_viv_preload_frame_count = 0;
	_viv_preload_frame_loaded_count = 0;
	_viv_preload_image_wide = 0;
	_viv_preload_image_high = 0;
}

static void _viv_clear_preload(void)
{
	_viv_clear_preload_frames();
	
	_viv_preload_fd->cFileName[0] = 0;
}

static BOOL _viv_open_from_filename(const wchar_t *filename)
{
	BOOL ret;
	WIN32_FIND_DATA fd;
	HANDLE h;
	wchar_t full_path_and_filename[STRING_SIZE];
	wchar_t cwd[STRING_SIZE];

	ret = FALSE;
	GetCurrentDirectory(STRING_SIZE,cwd);
	string_path_combine(full_path_and_filename,cwd,filename);

debug_printf("open filename: %S\n",full_path_and_filename);
	
	if ((os_GetFileAttributesExW) && (os_GetFileAttributesExW(full_path_and_filename,GetFileExInfoStandard,&fd)))
	{
		fd.dwReserved0 = 0;
		fd.dwReserved1 = 0;
		
		ret = TRUE;

		if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			// add subfolders and subsubfolders...
			_viv_playlist_add_path(full_path_and_filename);

			_viv_home(0,0);
		}
		else
		{
			string_copy(fd.cFileName,full_path_and_filename);
			
			_viv_open(&fd,0);
		}
	}
	else
	{
		h = FindFirstFile(full_path_and_filename,&fd);
		if (h != INVALID_HANDLE_VALUE)
		{
			wchar_t path[STRING_SIZE];
			
			ret = TRUE;

			string_get_path_part(path,full_path_and_filename);
		
			for(;;)
			{
				string_path_combine(full_path_and_filename,path,fd.cFileName);
					
				if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					_viv_playlist_add_path(full_path_and_filename);
				}
				else
				{
					string_copy(fd.cFileName,full_path_and_filename);
					_viv_playlist_add(&fd);
				}
					
				if (!FindNextFile(h,&fd))
				{
					break;
				}
			}

			_viv_home(0,0);
			
			FindClose(h);
		}
	}
	
	return ret;
}

// _viv_load_image_thread will be NULL if is_preload is 1.
static BOOL _viv_same_image(const WIN32_FIND_DATA *a, const WIN32_FIND_DATA *b)
{
    return a->nFileSizeHigh == b->nFileSizeHigh &&
        a->nFileSizeLow == b->nFileSizeLow &&
        CompareFileTime(&a->ftLastWriteTime, &b->ftLastWriteTime) == 0 &&
        string_compare(a->cFileName, b->cFileName) == 0;
}

static BOOL _viv_defer_detail_upgrade(const WIN32_FIND_DATA *fd,_viv_preview_t *cached)
{
    if(!_viv_retired_load || _viv_active_load || !_viv_preview.hbitmap ||
        !_viv_same_image(_viv_frame_fd,fd))return FALSE;
    /* This return does not present cached: release the copied bitmap here. */
    if(cached->hbitmap){DeleteObject(cached->hbitmap);cached->hbitmap=NULL;}
    _viv_load_image_next_fd=mem_alloc(sizeof(WIN32_FIND_DATA));
    *_viv_load_image_next_fd=*fd;
    _viv_load_image_next_is_preload=0;
    _viv_status_update();
    return TRUE;
}

static void _viv_take_recent_preview(const WIN32_FIND_DATA *file, _viv_preview_t *preview)
{
    unsigned i;
    for (i = 0; i < ARRAYSIZE(_viv_recent_previews); ++i)
    {
        if (_viv_recent_previews[i].image.hbitmap && _viv_same_image(&_viv_recent_previews[i].file, file))
        {
            _viv_preview_t *slot = &_viv_recent_previews[i].image;
            /* Hand out a copy and keep the cached one: stepping back and forth
               over the last images must not turn into a reload. */
            HBITMAP copy = _viv_copy_bitmap(slot->hbitmap, slot->wide, slot->high);
            if (!copy) return;
            *preview = *slot;
            preview->hbitmap = copy;
            _viv_recent_previews[i].used = ++_viv_recent_preview_slot;
            return;
        }
    }
}

static void _viv_free_directory(_viv_directory_t *directory)
{
    if (!directory) return;
    if (directory->thread) CloseHandle(directory->thread);
    if (directory->changes && directory->changes != INVALID_HANDLE_VALUE)
        FindCloseChangeNotification(directory->changes);
    free(directory->files);
    mem_free(directory);
}

/* Keep the already rendered picture while releasing a large original before
   the next foreground decode. Retaining both originals plus compressed input
   caused the mixed-format memory spike. Zoomed views and same-file detail
   requests keep their original pixels. */
static void _viv_retain_display_before_load(const WIN32_FIND_DATA *target)
{
    _viv_preview_t display={0};WIN32_FIND_DATA shown;
    const char *audit=getenv("FYTO_AUDIT_HANDOFF");
    if(audit && *audit){
        FILE *file=fopen(audit,"ab");
        if(file){fprintf(file,"%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
            _viv_frame_count,_viv_frame_loaded_count,_viv_1to1,_viv_zoom_pos,
            _viv_view_x,_viv_view_y,_viv_image_wide,_viv_image_high,
            _viv_frames && _viv_frames[0].mipmap!=NULL);fclose(file);}
    }

    if(!_viv_frames || _viv_frame_count!=1 || _viv_frame_loaded_count!=1 ||
        _viv_preview.hbitmap || _viv_is_slideshow || _viv_1to1 || _viv_zoom_pos || _viv_view_x || _viv_view_y ||
        _viv_same_image(_viv_frame_fd,target) ||
        (UINT64)_viv_image_wide*_viv_image_high*4<=32ull*1024*1024)return;
    if(!_viv_render_restore(_viv_frame_fd,&display)){
        _viv_mipmap_t *mip,*take=NULL;BITMAP info={0};int rw=0,rh=0;
        _viv_get_render_size(&rw,&rh);
        for(mip=_viv_frames[0].mipmap;mip;mip=mip->mipmap){
            BITMAP candidate;
            if(!mip->hbitmap || !GetObject(mip->hbitmap,sizeof(candidate),&candidate))continue;
            if(candidate.bmWidth<rw || candidate.bmHeight<rh)break;
            take=mip;info=candidate;
        }
        if(!take)return;
        display.hbitmap=take->hbitmap;take->hbitmap=NULL;
        display.wide=info.bmWidth;display.high=info.bmHeight;
        display.image_wide=_viv_image_wide;display.image_high=_viv_image_high;
        display.defer_detail=TRUE;
    }
    shown=*_viv_frame_fd;
    _viv_clear();
    _viv_preview=display;
    _viv_image_wide=display.image_wide;
    _viv_image_high=display.image_high;
    *_viv_frame_fd=shown;
    _viv_process_pending_clear();
}

static void _viv_open(WIN32_FIND_DATA *fd,int is_preload)
{
    fyto_cold_trace("open",fd->cFileName,0,0,is_preload);
    if (is_preload && *_viv_skipped_prefetch_fd.cFileName &&
        _viv_same_image(fd, &_viv_skipped_prefetch_fd)) return;
    if (!is_preload) _viv_skipped_prefetch_fd.cFileName[0] = 0;
    _viv_preview_t cached = {0};
    BOOL preserve_preload = FALSE;
    if (is_preload && (_viv_active_load || (_viv_load_image_next_fd && !_viv_load_image_next_is_preload) ||
        (*_viv_preload_fd->cFileName && _viv_same_image(_viv_preload_fd, fd) &&
         (_viv_preload_preview.hbitmap || _viv_preload_frames)))) return;
    if (!is_preload)
    {
        if(_viv_detail_requested && !_viv_same_image(fd,&_viv_detail_fd))_viv_drop_detail_actions();
        if (!_viv_dispatching_navigation && !_viv_same_image(fd, &_viv_requested_fd))
        {
            _viv_directory_step_count = 0;
            _viv_navigation_in_flight = 0;
        }
        os_copy_memory(&_viv_requested_fd, fd, sizeof(WIN32_FIND_DATA));
        if (_viv_load_image_next_fd)
        {
            mem_free(_viv_load_image_next_fd);
            _viv_load_image_next_fd = NULL;
        }
    }

debug_printf("open: %S last %S frame %S is_preload %d\n",fd->cFileName,_viv_last_fd->cFileName,_viv_frame_fd->cFileName,is_preload);

if ((_viv_load_image_thread) && (_viv_load_image_filename))
{
debug_printf("CURRENTLY LOADING %S preload %d\n",_viv_load_image_filename,_viv_load_is_preload);
	
}

	if (!is_preload)
	{
		if (_viv_file_not_found)
		{
			_viv_file_not_found = 0;
			
			_viv_status_update();
		}

		if (_viv_load_failed)
		{
			_viv_load_failed = 0;

			_viv_status_update();
		}
	}

	if ((is_preload) && (_viv_last_frames) && _viv_same_image(_viv_last_fd, fd))
	{
		// don't preload if its the same as last cache.
		// this can occur if you have a playlist or folder with only 2 items.
		return;
	}
	else
	if ((!is_preload) && (_viv_last_frames) && _viv_same_image(_viv_last_fd, fd))
	{
		// activate last cache
		// don't activate preload.
		_viv_should_activate_preload_on_load = 0;
		
		// stop loading
		debug_printf("SET TERMINATE (LAST)\n");
		_viv_cancel_load(FALSE);
		
		if (_viv_load_image_next_fd)
		{
			mem_free(_viv_load_image_next_fd);
			
			_viv_load_image_next_fd = NULL;
		}

		_viv_preload_fd->cFileName[0] = 0;
		
		_viv_status_update();

		_viv_activate_last();

		_viv_preload_next();

		return;
	}
	else
	if ((!is_preload) && !_viv_detail_required(fd) && (*_viv_preload_fd->cFileName) && _viv_same_image(_viv_preload_fd, fd) &&
		(_viv_load_is_preload || _viv_preload_preview.hbitmap || _viv_preload_frames))
	{
        /* A running speculative decode must not hide an existing rendered
           copy of this target. Progressive JPEG prefetches otherwise make a
           warm cache hit wait for the codec on every pass. */
        if(config_cache_last && !_viv_is_slideshow){
            _viv_take_recent_preview(fd,&cached);
            if(!cached.hbitmap)_viv_render_restore(fd,&cached);
            if(cached.hbitmap){
                _viv_cancel_load(FALSE);
                _viv_clear_preload();
                _viv_load_is_preload=0;
                _viv_should_activate_preload_on_load=0;
                *_viv_current_fd=*fd;
                cached.defer_detail=TRUE;
                _viv_show_preview(&cached,fd);
                _viv_preload_next();
                return;
            }
        }
		if (_viv_open_preload()) return;
	}
	else
	if ((!is_preload) && (_viv_load_image_thread) && (!_viv_load_image_terminate) && (_viv_load_image_filename) && _viv_same_image(_viv_load_fd, fd) &&
        (!_viv_detail_required(fd) || !_viv_active_load || !_viv_active_load->display_prefetch))
	{
		debug_printf("already loading...\n");
		// already loading this one..
        os_copy_memory(_viv_current_fd,fd,sizeof(WIN32_FIND_DATA));
		return;
	}
	
    if (!is_preload && !_viv_detail_required(fd))
    {
        if (_viv_preload_preview.hbitmap && _viv_same_image(_viv_preload_fd, fd))
        {
            cached = _viv_preload_preview;
            _viv_preload_preview.hbitmap = NULL;
        }
        else if (!_viv_is_slideshow && config_cache_last)
            _viv_take_recent_preview(fd, &cached);

        /* Nothing cached by the frame caches: fall back to the display-size
           bitmap painted for this file, so a return is instant instead of
           another read plus decode. The load below still upgrades it. */
        if (!cached.hbitmap && !_viv_is_slideshow && config_cache_last)
            _viv_render_restore(fd, &cached);

        // Keep the neighbor ready while the displayed JPEG gains its full-resolution frame.
        preserve_preload = !_viv_active_load && _viv_preview.hbitmap &&
            _viv_same_image(_viv_frame_fd, fd) && (_viv_preload_preview.hbitmap || _viv_preload_frames);
    }
    if (!preserve_preload) _viv_clear_preload();

    if (cached.hbitmap && cached.defer_detail && config_preload_next && !_viv_is_slideshow)
    {
        _viv_cancel_load(FALSE);
        _viv_load_is_preload = 0;
        _viv_should_activate_preload_on_load = 0;
        *_viv_current_fd = *fd;
        _viv_show_preview(&cached, fd);
        if (_viv_preview.defer_detail)
        {
            _viv_preload_next();
            return;
        }
    }

    if (!is_preload && !_viv_is_slideshow && _viv_load_image_thread && !_viv_retired_load)
    {
        // Let the new selection start while a stale codec call finishes.
        _viv_cancel_load(FALSE);
        SetThreadPriority(_viv_load_image_thread, THREAD_PRIORITY_BELOW_NORMAL);
        _viv_retired_load = _viv_active_load;
        _viv_active_load = NULL;
    }

    if(!is_preload && _viv_defer_detail_upgrade(fd,&cached))return;
	if (_viv_active_load)
	{
		// already loading a different image.
		// add it to the queue and cancel this one.
		debug_printf("SET TERMINATE (next)\n");
        _viv_cancel_load(_viv_is_slideshow && !_viv_load_is_preload &&
            !_viv_preview.hbitmap && _viv_load_image_allow_draw);
		
		if (_viv_load_image_next_fd)
		{
			mem_free(_viv_load_image_next_fd);
		}
		
		_viv_load_image_next_fd = (WIN32_FIND_DATA *)mem_alloc(sizeof(WIN32_FIND_DATA));
		os_copy_memory(_viv_load_image_next_fd,fd,sizeof(WIN32_FIND_DATA));
		_viv_load_image_next_is_preload = is_preload;
		
		_viv_status_update();
	}
	else
	{
		DWORD thread_id;
		RECT rect;
        _viv_load_job_t *job;
        if(!is_preload)_viv_retain_display_before_load(fd);
        job = mem_alloc(sizeof(*job));

		_viv_viewport_rect(&rect);

        ZeroMemory(job, sizeof(*job));
        job->filename = string_alloc(fd->cFileName);
        job->use_icm = config_icm;
        job->use_orientation = config_orientation;
        job->prefetch = is_preload;
        /* Original-resolution work is requested by zoom/export operations. */
        if (is_preload)
        {
            const UINT64 budget = FYTO_NEIGHBOR_BYTES / 4;
            UINT64 pixels = (UINT64)_viv_image_wide * _viv_image_high;
            UINT frames = max(1, _viv_frame_count);
            job->prefetch_pixels = pixels <= budget / frames ? budget - pixels * frames : 0;
        }
        /* A display-size prefetch is only meaningful in the plain fit view;
           when the user has zoomed, the existing frame prefetch (with its mipmap
           chain) is the better guess. */
        job->display_prefetch = !_viv_detail_required(fd) && (is_preload ||
            (!cached.hbitmap && !(_viv_preview.hbitmap && _viv_same_image(_viv_frame_fd, fd)))) &&
            !_viv_is_slideshow &&
            !_viv_zoom_pos && !_viv_1to1 && !_viv_explicit_fit &&
            _viv_dst_zoom_x_pos == _VIV_DST_ZOOM_ONE &&
            _viv_dst_zoom_y_pos == _VIV_DST_ZOOM_ONE;
        if (job->display_prefetch) _viv_get_display_env(&job->fit_env);
        job->have_preview = cached.hbitmap ||
            (!is_preload && _viv_preview.hbitmap && _viv_same_image(_viv_frame_fd, fd));
        _viv_active_load = job;
		_viv_load_image_allow_draw = 1;
		_viv_load_image_terminate = 0;
		_viv_load_is_preload = is_preload;
		_viv_preload_is_prev = _viv_last_is_prev;
		_viv_preload_state = 0;
		_viv_should_activate_preload_on_load = 0;
        job->render_wide = max(1, rect.right - rect.left);
        job->render_high = max(1, rect.bottom - rect.top);
		_viv_load_frame_count = 0;
		os_copy_memory(_viv_load_fd,fd,sizeof(WIN32_FIND_DATA));
		
		if (is_preload)
		{
			os_copy_memory(_viv_preload_fd,fd,sizeof(WIN32_FIND_DATA));
		}
		
debug_printf("LOAD %S is_preload %d\n",_viv_load_image_filename,is_preload);

        job->thread = CreateThread(NULL, 0, _viv_load_image_thread_proc, job, 0, &thread_id);
        if (!job->thread)
            _viv_reply_add(job, _VIV_REPLY_LOAD_IMAGE_FAILED, 0, NULL);
        else if (is_preload)
            SetThreadPriority(job->thread, THREAD_PRIORITY_BELOW_NORMAL);

		_viv_status_update();
	}
	
	if (!is_preload)
	{
		os_copy_memory(_viv_current_fd,fd,sizeof(WIN32_FIND_DATA));
        if (cached.hbitmap) _viv_show_preview(&cached, _viv_current_fd);
        else _viv_schedule_directory_scan();
	}
}

static BOOL _viv_open_pending_load(void)
{
    WIN32_FIND_DATA *fd = _viv_load_image_next_fd;
    if (!fd) return FALSE;
    _viv_load_image_next_fd = NULL;
    if (_viv_load_image_next_is_preload || string_compare(fd->cFileName, _viv_requested_fd.cFileName) == 0)
        _viv_open(fd, _viv_load_image_next_is_preload);
    mem_free(fd);
    return TRUE;
}

static BOOL _viv_detail_required(const WIN32_FIND_DATA *fd)
{
    return _viv_detail_requested && _viv_same_image(fd,&_viv_detail_fd);
}
static void _viv_drop_detail_actions(void)
{
    while(_viv_detail_head){
        fyto_detail_action_t *next=_viv_detail_head->next;
        mem_free(_viv_detail_head);_viv_detail_head=next;
    }
    _viv_detail_tail=NULL;_viv_detail_requested=FALSE;_viv_detail_generation++;
}
static BOOL _viv_request_full_detail(UINT command)
{
    fyto_detail_action_t *action;
    if(!*_viv_requested_fd.cFileName)return FALSE;
    if(_viv_frame_count && _viv_frames && _viv_same_image(_viv_frame_fd,&_viv_requested_fd))return FALSE;
    if(!_viv_detail_required(&_viv_requested_fd)){
        _viv_drop_detail_actions();_viv_detail_fd=_viv_requested_fd;_viv_detail_requested=TRUE;
    }
    if(command){
        action=mem_alloc(sizeof(*action));action->next=NULL;action->command=command;
        if(_viv_detail_tail)_viv_detail_tail->next=action;else _viv_detail_head=action;
        _viv_detail_tail=action;
    }
    _viv_preview.defer_detail=FALSE;
    if(!_viv_active_load || !_viv_same_image(_viv_load_fd,&_viv_detail_fd) || _viv_active_load->display_prefetch)
        _viv_open(&_viv_detail_fd,0);
    return TRUE;
}
static void _viv_complete_detail_actions(void)
{
    if(!_viv_detail_requested || !_viv_frame_count || !_viv_frames ||
        !_viv_same_image(_viv_frame_fd,&_viv_detail_fd) ||
        !_viv_same_image(&_viv_requested_fd,&_viv_detail_fd))return;
    _viv_detail_requested=FALSE;
    while(_viv_detail_head){
        fyto_detail_action_t *next=_viv_detail_head->next;
        PostMessageW(_viv_hwnd,FYTO_DETAIL_ACTION_EXECUTE,_viv_detail_head->command,_viv_detail_generation);
        mem_free(_viv_detail_head);_viv_detail_head=next;
    }
    _viv_detail_tail=NULL;
}

static void _viv_on_size(void)
{
    if (_viv_changing_frame)return;
    fyto_window_finish(_viv_hwnd,_viv_is_fullscreen || IsZoomed(_viv_hwnd));
	if (!_viv_prevent_on_size)
	{
		RECT rect;
		int wide;
		int high;
		
		GetClientRect(_viv_hwnd,&rect);
		wide = rect.right - rect.left;
		high = rect.bottom - rect.top;

		if (!IsIconic(_viv_hwnd))
		{
			if (!_viv_is_fullscreen)
			{
				int is_maximized;
				
				is_maximized = _viv_is_window_maximized(_viv_hwnd);
				
				config_maximized = is_maximized;
				
				if (!is_maximized && !_viv_fitting_window)
				{
					RECT window_rect;
					
					GetWindowRect(_viv_hwnd,&window_rect);
					
					config_wide = window_rect.right - window_rect.left;
					config_high = window_rect.bottom - window_rect.top;
				}
			}
		}
		
        {
            viv_footer_layout_t layout=viv_footer_layout(wide,high,os_logical_wide,os_logical_high,_viv_status_hwnd!=NULL,_viv_toolbar_hwnd!=NULL,_viv_toolbar_get_wide());
            if(_viv_status_hwnd){SetWindowPos(_viv_status_hwnd,HWND_TOP,layout.info_x,layout.y,layout.info_width,layout.height,SWP_NOACTIVATE);_viv_status_update();}
            if(_viv_toolbar_hwnd){SetWindowPos(_viv_rebar_hwnd,HWND_BOTTOM,0,layout.y,wide,layout.height,SWP_NOACTIVATE);SetWindowPos(_viv_toolbar_hwnd,0,layout.tools_x,3,layout.tools_width,layout.height-3,SWP_NOZORDER|SWP_NOACTIVATE);}
            high-=layout.height;
        }

		exif_set_background(_viv_exif_background());exif_layout(_viv_hwnd,0,_viv_get_status_high()+_viv_get_controls_high());
		wide -= exif_sidebar_width(_viv_hwnd);
		
		{
		
			int rw;
			int rh;
			double new_view_x;
			double new_view_y;

			_viv_get_render_size(&rw,&rh);
		
			new_view_x = (int)(((_viv_view_ix * rw) / _viv_image_wide) + 0.5) + (((_viv_dst_pos_x - 250) * (wide*2)) / 1000) - (wide / 2) - (rw / 2);
			new_view_y = (int)(((_viv_view_iy * rh) / _viv_image_high) + 0.5) + (((_viv_dst_pos_y - 250) * (high*2)) / 1000) - (high / 2) - (rh / 2);
	
	debug_printf("RESTORE VIEW x %d y %d ix %d iy %d rw %d rh %d wide %d high %d\n",(int)(new_view_x),(int)(new_view_y),(int)_viv_view_ix,(int)_viv_view_iy,rw,rh,wide,high)		;
	//		_viv_view_set((int)(_viv_view_ix * (double)rw),(int)(_viv_view_iy * (double)rh),1);
			_viv_view_set((int)new_view_x,(int)new_view_y,1);
		}

		_viv_toolbar_update_buttons();
	}
}

static void _viv_command(int command_id)
{
	_viv_command_with_is_key_repeat(command_id,0);
}

static void _viv_command_with_is_key_repeat(int command_id,int is_key_repeat)
{
    switch(command_id){
        case VIV_ID_EDIT_COPY_IMAGE:case VIV_ID_FILE_PRINT:
        case VIV_ID_EDIT_ROTATE_90:case VIV_ID_EDIT_ROTATE_270:case VIV_ID_VIEW_1TO1:
            if(_viv_request_full_detail(command_id))return;
            break;
    }
	// Parse the menu selections:
	switch (command_id)
	{
		case VIV_ID_VIEW_ZOOM_IN:
			_viv_zoom_in(0,0,0,0);
			break;

		case VIV_ID_VIEW_ZOOM_OUT:
			_viv_zoom_in(1,0,0,0);
			break;

		case VIV_ID_VIEW_ZOOM_RESET:
			_viv_1to1 = 0;
			_viv_zoom_pos = 0;
			_viv_view_set(_viv_view_x,_viv_view_y,1);
			InvalidateRect(_viv_hwnd,0,FALSE);
			break;
	
		case VIV_ID_HELP_HELP:
			{
				static const wchar_t keys[]=
					L"← → / PgUp PgDn  上一张 / 下一张\n"
					L"Home / End       第一张 / 最后一张\n"
					L"↑ ↓              幻灯片加快 / 减慢\n"
					L"Ctrl + ↑ ↓       动画加快 / 减慢\n"
					L"P                暂停 / 继续幻灯片\n"
					L"Ctrl + Space     播放 / 暂停动画\n"
					L"Alt + Enter      全屏\n"
					L"F11              放映幻灯片\n"
					L"Ctrl + 0         缩放重置\n"
					L"Ctrl + Alt + 0   1:1\n"
					L"Alt + 1/2/3/4    窗口 50% / 100% / 200% / 自适应\n"
					L"1                切换标准 / 极简模式\n"
					L"A                显示 / 隐藏 EXIF 面板\n"
					L"Ctrl + C         复制图片\n"
					L"Ctrl + O         打开图片\n"
					L"F2               重命名\n"
					L"Del              删除当前图片（Shift + Del 永久删除）\n"
					L"Esc              取消操作 / 退出全屏 / 关闭窗口";
				MessageBoxW(_viv_hwnd,keys,config_language?L"快捷键":L"Shortcuts",MB_OK|MB_ICONINFORMATION);
			}
			break;
			
		case VIV_ID_HELP_COMMAND_LINE_OPTIONS:
			_viv_command_line_options();
			break;
			
		case VIV_ID_HELP_DONATE:
			ShellExecuteA(_viv_hwnd,NULL,"https://github.com/heytoby/fyto",NULL,NULL,SW_SHOWNORMAL);
			break;
			
		case 60003: fyto_format_dialog(_viv_hwnd); break;
        case 60004: fyto_check_updates(_viv_hwnd); break;
        case VIV_ID_HELP_ABOUT:
			DialogBox(os_hinstance,MAKEINTRESOURCE(IDD_ABOUT),_viv_hwnd,_viv_about_proc);
			break;
			
		case VIV_ID_HELP_WEBSITE:
			ShellExecuteA(_viv_hwnd,NULL,"https://github.com/heytoby/fyto",NULL,NULL,SW_SHOWNORMAL);
			break;
			
		case VIV_ID_FILE_EXIT:
			_viv_exit();
			break;
		
		case VIV_ID_NAV_PREV:
			_viv_next_manual(1, is_key_repeat);
			break;
		
		case VIV_ID_NAV_NEXT:
			_viv_next_manual(0, is_key_repeat);
			break;
		
		case VIV_ID_NAV_HOME:
			_viv_home(0,0);
			break;
		
		case VIV_ID_NAV_END:
			_viv_home(1,0);
			break;
			
		case VIV_ID_NAV_SHUFFLE:
			config_shuffle = !config_shuffle;
			
			if (!config_shuffle)
			{
				// create a new shuffle list.
				if (_viv_playlist_shuffle_indexes)
				{
					mem_free(_viv_playlist_shuffle_indexes);

					_viv_playlist_shuffle_indexes = 0;
					_viv_playlist_shuffle_allocated = 0;
				}
			}
			
			// clear preload
			_viv_clear_loading_preload();
			_viv_clear_preload();
			_viv_clear_last();
			
			// preload again.
			if (!_viv_load_image_thread)
			{
				_viv_preload_next();
			}
			break;
		
		case VIV_ID_NAV_SORT_NAME:
		case VIV_ID_NAV_SORT_SIZE:
		case VIV_ID_NAV_SORT_DATE_MODIFIED:
		case VIV_ID_NAV_SORT_DATE_CREATED:
		case VIV_ID_NAV_SORT_FULL_PATH:

			if (config_nav_sort == command_id - VIV_ID_NAV_SORT_NAME)
			{
				config_nav_sort_ascending = !config_nav_sort_ascending;
			}
			else
			{
				switch(command_id)
				{
					case VIV_ID_NAV_SORT_NAME:
						config_nav_sort = CONFIG_NAV_SORT_NAME;
						config_nav_sort_ascending = 1;
						break;

					case VIV_ID_NAV_SORT_FULL_PATH:
						config_nav_sort = CONFIG_NAV_SORT_FULL_PATH_AND_FILENAME;
						config_nav_sort_ascending = 1;
						break;
						
					case VIV_ID_NAV_SORT_DATE_MODIFIED:
						config_nav_sort = CONFIG_NAV_SORT_DATE_MODIFIED;
						config_nav_sort_ascending = 0;
						break;
						
					case VIV_ID_NAV_SORT_DATE_CREATED:
						config_nav_sort = CONFIG_NAV_SORT_DATE_CREATED;
						config_nav_sort_ascending = 0;
						break;
						
					case VIV_ID_NAV_SORT_SIZE:
						config_nav_sort = CONFIG_NAV_SORT_SIZE;
						config_nav_sort_ascending = 0;
						break;
				}
			}
			
			// clear preload and last
			_viv_clear_loading_preload();
			_viv_clear_preload();
			_viv_clear_last();
			
			break;
		
		case VIV_ID_NAV_SORT_ASCENDING:
			config_nav_sort_ascending = 1;
			
			// clear preload and last
			_viv_clear_loading_preload();
			_viv_clear_preload();
			_viv_clear_last();
			
			break;
			
		case VIV_ID_NAV_SORT_DESCENDING:
			config_nav_sort_ascending = 0;
			
			// clear preload and last
			_viv_clear_loading_preload();
			_viv_clear_preload();
			_viv_clear_last();
			
			break;
		
		case VIV_ID_SLIDESHOW_PLAY_ONLY:
			if (!_viv_is_slideshow)
			{
				_viv_pause();
			}
			break;

		case VIV_ID_SLIDESHOW_PAUSE_ONLY:
			if (_viv_is_slideshow)
			{
				_viv_pause();
			}
			break;
		
		case VIV_ID_SLIDESHOW_STOP:
			if (_viv_is_slideshow)
			{
				_viv_pause();
			}
			break;

		case VIV_ID_SLIDESHOW_PAUSE:
			_viv_pause();
			break;
			
		case VIV_ID_SLIDESHOW_RATE_DEC:
			_viv_increase_rate(1);
			break;
			
		case VIV_ID_SLIDESHOW_RATE_INC:
			_viv_increase_rate(0);
			break;

		case VIV_ID_ANIMATION_PLAY_PAUSE:
			_viv_animation_pause();
			break;

		case VIV_ID_ANIMATION_JUMP_FORWARD_MEDIUM:
			_viv_frame_skip(config_medium_jump);
			break;

		case VIV_ID_ANIMATION_JUMP_BACKWARD_MEDIUM:
			_viv_frame_skip(-config_medium_jump);
			break;

		case VIV_ID_ANIMATION_JUMP_FORWARD_SHORT:
			_viv_frame_skip(config_short_jump);
			break;

		case VIV_ID_ANIMATION_JUMP_BACKWARD_SHORT:
			_viv_frame_skip(-config_short_jump);
			break;

		case VIV_ID_ANIMATION_JUMP_FORWARD_LONG:
			_viv_frame_skip(config_long_jump);
			break;

		case VIV_ID_ANIMATION_JUMP_BACKWARD_LONG:
			_viv_frame_skip(-config_long_jump);
			break;

		case VIV_ID_ANIMATION_FRAME_STEP:
			_viv_frame_step();
			break;

		case VIV_ID_ANIMATION_FRAME_PREV:
			_viv_frame_prev();
			break;

		case VIV_ID_ANIMATION_FRAME_HOME:
			_viv_frame_looped = 0;
			
			if (_viv_animation_play)
			{
				_viv_animation_play = 0;
			}

			if (_viv_frame_count > 1)			
			{
				_viv_frame_position = 0;
				_viv_animation_timer_tick_start = os_get_tick_count();
				_viv_timer_tick = 0;

				_viv_update_src_pixel(1,0);
				_viv_status_update();
					
				InvalidateRect(_viv_hwnd,NULL,FALSE);
				UpdateWindow(_viv_hwnd);
			}
			
			break;

		case VIV_ID_ANIMATION_FRAME_END:

			_viv_frame_looped = 0;
			
			if (_viv_animation_play)
			{
				_viv_animation_play = 0;
			}

			if (_viv_frame_count > 1)
			{
				_viv_frame_position = _viv_frame_loaded_count - 1;
				_viv_animation_timer_tick_start = os_get_tick_count();
				_viv_timer_tick = 0;

				_viv_update_src_pixel(1,0);
				_viv_status_update();
					
				InvalidateRect(_viv_hwnd,NULL,FALSE);
				UpdateWindow(_viv_hwnd);
			}
			
			break;

		case VIV_ID_ANIMATION_RATE_DEC:
			_viv_increase_animation_rate(1);
			break;
			
		case VIV_ID_ANIMATION_RATE_INC:
			_viv_increase_animation_rate(0);
			break;

		case VIV_ID_ANIMATION_RATE_RESET:
			_viv_reset_animation_rate();
			break;

		case VIV_ID_SLIDESHOW_RATE_250: _viv_set_rate(250); break;
		case VIV_ID_SLIDESHOW_RATE_500: _viv_set_rate(500); break;
		case VIV_ID_SLIDESHOW_RATE_1000: _viv_set_rate(1000); break;
		case VIV_ID_SLIDESHOW_RATE_2000: _viv_set_rate(2000); break;
		case VIV_ID_SLIDESHOW_RATE_3000: _viv_set_rate(3000); break;
		case VIV_ID_SLIDESHOW_RATE_4000: _viv_set_rate(4000); break;
		case VIV_ID_SLIDESHOW_RATE_5000: _viv_set_rate(5000); break;
		case VIV_ID_SLIDESHOW_RATE_6000: _viv_set_rate(6000); break;
		case VIV_ID_SLIDESHOW_RATE_7000: _viv_set_rate(7000); break;
		case VIV_ID_SLIDESHOW_RATE_8000: _viv_set_rate(8000); break;
		case VIV_ID_SLIDESHOW_RATE_9000: _viv_set_rate(9000); break;
		case VIV_ID_SLIDESHOW_RATE_10000: _viv_set_rate(10000); break;
		case VIV_ID_SLIDESHOW_RATE_20000: _viv_set_rate(20000); break;
		case VIV_ID_SLIDESHOW_RATE_30000: _viv_set_rate(30000); break;
		case VIV_ID_SLIDESHOW_RATE_40000: _viv_set_rate(40000); break;
		case VIV_ID_SLIDESHOW_RATE_50000: _viv_set_rate(50000); break;
		case VIV_ID_SLIDESHOW_RATE_60000: _viv_set_rate(60000); break;
		case VIV_ID_SLIDESHOW_RATE_CUSTOM: _viv_set_custom_rate(); break;
			
		case VIV_ID_VIEW_CAPTION:
			config_show_caption = !config_show_caption;
			_viv_update_frame(NULL);
			break;
			
		case VIV_ID_VIEW_THICKFRAME:
			config_show_thickframe = !config_show_thickframe;
			_viv_update_frame(NULL);
			break;
			
		case VIV_ID_VIEW_MENU:
			config_show_menu = !config_show_menu;
			_viv_update_frame(NULL);
			break;
			
		case VIV_ID_VIEW_STATUS:
			config_show_status = 0;
			_viv_update_frame(NULL);
			break;
			
		case VIV_ID_VIEW_CONTROLS:
			config_show_controls = 0;
			_viv_update_frame(NULL);
			break;
			
		case VIV_ID_VIEW_PRESET_1:
			_viv_set_view_mode(FALSE);
			break;

		case VIV_ID_VIEW_PRESET_3:
			_viv_set_view_mode(TRUE);
			break;

		case VIV_ID_VIEW_REFRESH:
			_viv_refresh();
			break;
			
		case VIV_ID_VIEW_ALLOW_SHRINKING:
			_viv_1to1 = 0;
			config_allow_shrinking = !config_allow_shrinking;
			
			_viv_on_size();
			InvalidateRect(_viv_hwnd,0,FALSE);

			break;
			
		case VIV_ID_VIEW_KEEP_ASPECT_RATIO:
			_viv_1to1 = 0;
			config_keep_aspect_ratio = !config_keep_aspect_ratio;
			
			_viv_on_size();
			InvalidateRect(_viv_hwnd,0,FALSE);
			break;
			
		case VIV_ID_VIEW_FILL_WINDOW:
		
			_viv_1to1 = 0;
			if (_viv_is_fullscreen)
			{
				config_fullscreen_fill_window = !config_fullscreen_fill_window;
			}
			else
			{
				config_fill_window = !config_fill_window;
			}
			
			_viv_on_size();
			InvalidateRect(_viv_hwnd,0,FALSE);
			break;
		
		case VIV_ID_VIEW_FULLSCREEN:

			_viv_toggle_fullscreen();
			break;		
			
		case VIV_ID_VIEW_EXIF:
			config_show_exif = !config_show_exif;
			exif_sync(_viv_hwnd,_viv_current_fd ? _viv_current_fd->cFileName : L"",1);
			_viv_fit_image_window();
			_viv_on_size();InvalidateRect(_viv_hwnd,NULL,FALSE);
			break;

		case VIV_ID_VIEW_TOGGLE_FIT_100:
			_viv_toggle_fit_100();
			break;

		case VIV_ID_VIEW_1TO1:
			_viv_view_1to1();
			break;		
			
		case VIV_ID_VIEW_BESTFIT:
			_viv_explicit_fit = 0;
			_viv_zoom_pos = 0;
			_viv_1to1 = 0;
			_viv_view_set(0,0,1);
			InvalidateRect(_viv_hwnd,0,FALSE);
			break;
			
		case VIV_ID_VIEW_SLIDESHOW:

			_viv_slideshow();
						
			break;
			
		case VIV_ID_VIEW_WINDOW_SIZE_50:
		case VIV_ID_VIEW_WINDOW_SIZE_100:
		case VIV_ID_VIEW_WINDOW_SIZE_200:
		case VIV_ID_VIEW_WINDOW_SIZE_AUTO_FIT:
			if (_viv_is_fullscreen)
			{
				_viv_toggle_fullscreen();
			}
		
			// get out of fullscreen mode.
			if (_viv_is_window_maximized(_viv_hwnd))
			{
				ShowWindow(_viv_hwnd,SW_RESTORE);
			}
		
			if (((_viv_image_wide) && (_viv_image_high)) || (command_id == VIV_ID_VIEW_WINDOW_SIZE_AUTO_FIT))
			{
				RECT rect;
				int wide;
				int high;
				int client_wide;
				int client_high;
				int midx;
				int midy;
				RECT monitor_rect;
				RECT window_rect;
				RECT client_rect;

				
				GetWindowRect(_viv_hwnd,&rect);
				midx = (rect.left + rect.right) / 2;
				midy = (rect.top + rect.bottom) / 2;
				
				rect.left = 0;
				rect.top = 0;
				
				switch(command_id)
				{
					case VIV_ID_VIEW_WINDOW_SIZE_50:
						rect.right = _viv_image_wide / 2;
						rect.bottom = _viv_image_high / 2;
						break;
						
					case VIV_ID_VIEW_WINDOW_SIZE_100:
						rect.right = _viv_image_wide;
						rect.bottom = _viv_image_high;
						break;
						
					case VIV_ID_VIEW_WINDOW_SIZE_200:
						rect.right = _viv_image_wide * 2;
						rect.bottom = _viv_image_high * 2;
						break;
						
					case VIV_ID_VIEW_WINDOW_SIZE_AUTO_FIT:
					
						// use full screen to calculate auto-fit size.
						os_MonitorRectFromWindow(_viv_hwnd,1,&monitor_rect);
						
						if (config_auto_fit_wide_div)
						{
							rect.right = ((monitor_rect.right - monitor_rect.left) * config_auto_fit_wide_mul) / config_auto_fit_wide_div;
						}

						if (config_auto_fit_high_div)
						{
							rect.bottom = ((monitor_rect.bottom - monitor_rect.top) * config_auto_fit_high_mul) / config_auto_fit_high_div;
						}
						
						break;
				}
				
				client_wide = rect.right - rect.left;
				client_high = rect.bottom - rect.top + _viv_get_status_high() + _viv_get_controls_high();
				
				AdjustWindowRect(&rect,GetWindowStyle(_viv_hwnd),GetMenu(_viv_hwnd) ? TRUE : FALSE);

debug_printf("%d %d | %d %d %d %d\n",midx,midy,rect.left,rect.top,rect.right,rect.bottom);
				
				wide = rect.right - rect.left;
				high = rect.bottom - rect.top + _viv_get_status_high() + _viv_get_controls_high();
				
				os_MonitorRectFromWindow(_viv_hwnd,0,&monitor_rect);
				
				if (wide > monitor_rect.right - monitor_rect.left)
				{
					wide = monitor_rect.right - monitor_rect.left;
				}
				
				if (high > monitor_rect.bottom - monitor_rect.top)
				{
					high = monitor_rect.bottom - monitor_rect.top;
				}
				
				rect.left = midx - (wide / 2);
				rect.top = midy - (high / 2);
				rect.right = midx - (wide / 2) + wide;
				rect.bottom = midy - (high / 2) + high;
				
				{HMODULE dwm=LoadLibraryW(L"dwmapi.dll");if(dwm){typedef HRESULT (WINAPI *set_attr_t)(HWND,DWORD,LPCVOID,DWORD);set_attr_t set_attr=(set_attr_t)GetProcAddress(dwm,"DwmSetWindowAttribute");if(set_attr){int policy=1;set_attr(_viv_hwnd,2,&policy,sizeof(policy));}FreeLibrary(dwm);}}
    SetWindowPos(_viv_hwnd,0,0,0,0,0,SWP_NOMOVE|SWP_NOSIZE|SWP_NOZORDER|SWP_NOACTIVATE|SWP_FRAMECHANGED);
    os_make_rect_completely_visible(_viv_hwnd,&rect);
				
debug_printf("SWP %d %d %d %d\n",rect.left,rect.top,rect.right - rect.left,rect.bottom - rect.top);

				// filling the window with White before SetWindowPos prevents garbage from showing.
				// the white flash is worse than the garbage.
				SetWindowPos(_viv_hwnd,0,rect.left,rect.top,rect.right - rect.left,rect.bottom - rect.top,SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS);

				// re-get the window size.
				GetWindowRect(_viv_hwnd,&window_rect);
				
				if ((window_rect.right - window_rect.left > wide) || (window_rect.bottom - window_rect.top > high))
				{
					// window is larger than requested.
					// reposition with new width/height.
					wide = window_rect.right - window_rect.left;
					high = window_rect.bottom - window_rect.top;
					
					rect.left = midx - (wide / 2);
					rect.top = midy - (high / 2);
					rect.right = midx - (wide / 2) + wide;
					rect.bottom = midy - (high / 2) + high;
					
					os_make_rect_completely_visible(_viv_hwnd,&rect);
					
	debug_printf("SWP2 %d %d %d %d\n",rect.left,rect.top,rect.right - rect.left,rect.bottom - rect.top)	;
					
					SetWindowPos(_viv_hwnd,0,rect.left,rect.top,rect.right - rect.left,rect.bottom - rect.top,SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS);
					
					// re-get the window size.
					GetWindowRect(_viv_hwnd,&window_rect);
				}

				// re-get the client rect.
				
				GetClientRect(_viv_hwnd,&client_rect);
				
				if ((client_wide > client_rect.right - client_rect.left) || (client_high > client_rect.bottom - client_rect.top))
				{
					// client rect is too small, adjust...
					wide = (window_rect.right - window_rect.left);
					high = (window_rect.bottom - window_rect.top);
					
					if (client_wide > client_rect.right - client_rect.left)
					{
						wide += client_wide - (client_rect.right - client_rect.left);
					}
					
					if (client_high > client_rect.bottom - client_rect.top)
					{
						high += client_high - (client_rect.bottom - client_rect.top);
					}
					
					rect.left = midx - (wide / 2);
					rect.top = midy - (high / 2);
					rect.right = midx - (wide / 2) + wide;
					rect.bottom = midy - (high / 2) + high;
					
					os_make_rect_completely_visible(_viv_hwnd,&rect);

					// avoid the 2nd SetWindowPos call if nothing changes.
					if ((rect.left != window_rect.left) || (rect.top != window_rect.top) || (rect.right != window_rect.right) || (rect.bottom != window_rect.bottom))
					{
	//SWP3 0 0 3174 5113					
		debug_printf("SWP3 %d %d %d %d\n",rect.left,rect.top,rect.right - rect.left,rect.bottom - rect.top)								;
						
						SetWindowPos(_viv_hwnd,0,rect.left,rect.top,rect.right - rect.left,rect.bottom - rect.top,SWP_NOZORDER|SWP_NOACTIVATE|SWP_NOCOPYBITS);					
					}
				}
			}	
			break;
			
		case VIV_ID_VIEW_PANSCAN_INCREASE_SIZE:
			_viv_dst_zoom_set(_viv_dst_zoom_x_pos + 1,_viv_dst_zoom_y_pos + 1);
			break;
			
		case VIV_ID_VIEW_PANSCAN_DECREASE_SIZE:
			_viv_dst_zoom_set(_viv_dst_zoom_x_pos - 1,_viv_dst_zoom_y_pos - 1);
			break;
			
		case VIV_ID_VIEW_PANSCAN_INCREASE_WIDTH:
			_viv_dst_zoom_set(_viv_dst_zoom_x_pos + 1,_viv_dst_zoom_y_pos);
			break;
			
		case VIV_ID_VIEW_PANSCAN_DECREASE_WIDTH:
			_viv_dst_zoom_set(_viv_dst_zoom_x_pos - 1,_viv_dst_zoom_y_pos);
			break;
			
		case VIV_ID_VIEW_PANSCAN_INCREASE_HEIGHT:
			_viv_dst_zoom_set(_viv_dst_zoom_x_pos,_viv_dst_zoom_y_pos + 1);
			break;
			
		case VIV_ID_VIEW_PANSCAN_DECREASE_HEIGHT:
			_viv_dst_zoom_set(_viv_dst_zoom_x_pos,_viv_dst_zoom_y_pos - 1);
			break;
			
		case VIV_ID_VIEW_PANSCAN_MOVE_RIGHT:
			_viv_dst_pos_set(_viv_dst_pos_x + 5,_viv_dst_pos_y);
			break;
			
		case VIV_ID_VIEW_PANSCAN_MOVE_LEFT:
			_viv_dst_pos_set(_viv_dst_pos_x - 5,_viv_dst_pos_y);
			break;
			
		case VIV_ID_VIEW_PANSCAN_MOVE_UP:
			_viv_dst_pos_set(_viv_dst_pos_x,_viv_dst_pos_y - 5);
			break;
			
		case VIV_ID_VIEW_PANSCAN_MOVE_DOWN:
			_viv_dst_pos_set(_viv_dst_pos_x,_viv_dst_pos_y + 5);
			break;

		case VIV_ID_VIEW_PANSCAN_MOVE_UP_LEFT:
			_viv_dst_pos_set(_viv_dst_pos_x - 5,_viv_dst_pos_y - 5);
			break;
			
		case VIV_ID_VIEW_PANSCAN_MOVE_UP_RIGHT:
			_viv_dst_pos_set(_viv_dst_pos_x + 5,_viv_dst_pos_y - 5);
			break;
			
		case VIV_ID_VIEW_PANSCAN_MOVE_DOWN_LEFT:
			_viv_dst_pos_set(_viv_dst_pos_x - 5,_viv_dst_pos_y + 5);
			break;
			
		case VIV_ID_VIEW_PANSCAN_MOVE_DOWN_RIGHT:
			_viv_dst_pos_set(_viv_dst_pos_x + 5,_viv_dst_pos_y + 5);
			break;
			
		case VIV_ID_VIEW_PANSCAN_MOVE_CENTER:
			_viv_dst_pos_x = 500;
			_viv_dst_pos_y = 500;
			InvalidateRect(_viv_hwnd,NULL,FALSE);
			_viv_status_update_temp_pos_zoom();	
			break;
			
		case VIV_ID_VIEW_PANSCAN_RESET:
			_viv_dst_pos_x = 500;
			_viv_dst_pos_y = 500;
			InvalidateRect(_viv_hwnd,NULL,FALSE);
			_viv_dst_zoom_set(_VIV_DST_ZOOM_ONE,_VIV_DST_ZOOM_ONE);		
			break;
			
		case VIV_ID_VIEW_ONTOP_ALWAYS:
			config_ontop = config_ontop != 1;
			_viv_update_ontop();
			break;
						
		case VIV_ID_VIEW_ONTOP_WHILE_PLAYING_OR_ANIMATING:
			config_ontop = 2;
			_viv_update_ontop();
			break;
						
		case VIV_ID_VIEW_ONTOP_NEVER:
			config_ontop = 0;
			_viv_update_ontop();
			break;
						
		case VIV_ID_VIEW_OPTIONS:
			_viv_options();
			break;
			
		case VIV_ID_EDIT_COPY:
			_viv_copy(0);
			break;

		case VIV_ID_EDIT_COPY_FILENAME:
			_viv_copy_filename();
			break;

		case VIV_ID_EDIT_COPY_IMAGE:
			_viv_copy_image();
			break;

		case VIV_ID_EDIT_PASTE:
			SendMessage(_viv_hwnd,WM_PASTE,0,0);
			break;

		case VIV_ID_EDIT_CUT:
			_viv_copy(1);
			break;
			
		case VIV_ID_FILE_OPEN_FILE:
		case VIV_ID_FILE_ADD_FILE:
			{
				OPENFILENAME ofn;
				wchar_t tobuf[STRING_SIZE+1];
				wchar_t filter_wbuf[STRING_SIZE];
				wchar_t title_wbuf[STRING_SIZE];
				
				os_zero_memory(&ofn,sizeof(OPENFILENAME));

				string_copy(tobuf,_viv_last_open_file ? _viv_last_open_file : L"");

				string_copy_utf8_double_null(filter_wbuf,l10n_text("All Image Files\000*.bmp;*.gif;*.ico;*.jpeg;*.jpg;*.png;*.tif;*.tiff;*.webp\000*.* (All Files)\000*.*\000"));

				string_copy_utf8(title_wbuf,l10n_text("Open Image"));
				
				ofn.lStructSize = sizeof(OPENFILENAME);
				ofn.hwndOwner = _viv_hwnd;
				ofn.hInstance = os_hinstance;
				ofn.lpstrFilter = filter_wbuf;
				ofn.nFilterIndex = 1;
				ofn.lpstrFile = tobuf;
				ofn.nMaxFile = STRING_SIZE;
				ofn.lpstrTitle = title_wbuf;
				ofn.Flags = OFN_ENABLESIZING | OFN_NOCHANGEDIR;
				
				if (GetOpenFileName(&ofn))
				{
					if (_viv_random)
					{
						mem_free(_viv_random);
						
						_viv_random = 0;
					}
					
					if (command_id == VIV_ID_FILE_OPEN_FILE)
					{
						_viv_playlist_clearall();
	
						_viv_open_from_filename(ofn.lpstrFile);
					}
					else
					{
						// add current?
						_viv_playlist_add_current_if_empty();
					
						_viv_playlist_add_filename(ofn.lpstrFile);
					}
					
					if (_viv_last_open_file)
					{
						mem_free(_viv_last_open_file);
					}
					
					_viv_last_open_file = string_alloc(ofn.lpstrFile);
				}
			}
			break;
			
		case VIV_ID_FILE_OPEN_FOLDER:
		case VIV_ID_FILE_ADD_FOLDER:
			
			{
				wchar_t filename[STRING_SIZE];
				
				string_copy(filename,_viv_last_open_folder ? _viv_last_open_folder : L"");
				
				if (os_browse_for_folder(_viv_hwnd,filename))
				{
					if (_viv_random)
					{
						mem_free(_viv_random);
						
						_viv_random = 0;
					}
					
					if (command_id == VIV_ID_FILE_OPEN_FOLDER)
					{
						_viv_playlist_clearall();
					}
					else
					{
						_viv_playlist_add_current_if_empty();
					}
					
					_viv_playlist_add_path(filename);

					if (_viv_last_open_folder)
					{
						mem_free(_viv_last_open_folder);
					}
					
					_viv_last_open_folder = string_alloc(filename);

					if (command_id == VIV_ID_FILE_OPEN_FOLDER)
					{
						_viv_home(0,0);
					}
				}
			}
			
			break;
			
		case VIV_ID_FILE_DELETE:
			_viv_delete((GetKeyState(VK_SHIFT) < 0) ? 1 : 0);
			break;

		case VIV_ID_FILE_DELETE_RECYCLE:
			_viv_delete(0);
			break;

		case VIV_ID_FILE_DELETE_PERMANENTLY:
			_viv_delete(1);
			break;

		case VIV_ID_FILE_RENAME:
			_viv_rename();
			break;
			
		case VIV_ID_NAV_JUMPTO:
			_viv_show_jumpto();
			break;
			
		case VIV_ID_FILE_PREVIEW:
			_viv_file_preview();
			break;

		case VIV_ID_FILE_PRINT:
			_viv_file_print();
			break;

		case VIV_ID_FILE_SET_DESKTOP_WALLPAPER:
			_viv_file_set_desktop_wallpaper();
			break;
			
		case VIV_ID_EDIT_ROTATE_270:
			if (_viv_frame_count && !is_key_repeat)_viv_edit_rotate(1);
			break;
			
		case VIV_ID_EDIT_ROTATE_90:
			if (_viv_frame_count && !is_key_repeat)_viv_edit_rotate(0);
			break;
			
		case VIV_ID_FILE_CLOSE:
			_viv_blank();
			break;
	
		case VIV_ID_FILE_EDIT:
			_viv_file_edit();
			break;

		case VIV_ID_FILE_OPEN_FILE_LOCATION:
			_viv_open_file_location();
			break;
			
		case VIV_ID_FILE_OPEN_EVERYTHING_SEARCH:	
			_viv_search_everything(0);
			break;
			
		case VIV_ID_FILE_ADD_EVERYTHING_SEARCH:	
			_viv_search_everything(1);
			break;
			
		case VIV_ID_FILE_PROPERTIES:
			_viv_properties();
			break;
			
		case VIV_ID_EDIT_COPY_TO:
		case VIV_ID_EDIT_MOVE_TO:
		{
			if (*_viv_current_fd->cFileName)
			{
				OPENFILENAME ofn;
				wchar_t tobuf[STRING_SIZE+1];
				wchar_t filter_wbuf[STRING_SIZE];
				wchar_t title_wbuf[STRING_SIZE];
				
				os_zero_memory(&ofn,sizeof(OPENFILENAME));
				
				string_copy(tobuf,_viv_current_fd->cFileName);
				string_copy_utf8_double_null(filter_wbuf,l10n_text("*.* (All Files)\000*.*\000"));
				string_copy_utf8(title_wbuf,command_id == VIV_ID_EDIT_COPY_TO ? (const utf8_t *)l10n_text("Copy To") : (const utf8_t *)l10n_text("Move To"));
				
				ofn.lStructSize = sizeof(OPENFILENAME);
				ofn.hwndOwner = _viv_hwnd;
				ofn.hInstance = os_hinstance;
				ofn.lpstrFilter = filter_wbuf;
				ofn.nFilterIndex = 1;
				ofn.lpstrFile = tobuf;
				ofn.nMaxFile = STRING_SIZE;
				ofn.lpstrTitle = title_wbuf;
				ofn.Flags = OFN_ENABLESIZING | OFN_OVERWRITEPROMPT | OFN_NOCHANGEDIR;
				
				if (GetSaveFileName(&ofn))
				{	
					SHFILEOPSTRUCT shfileop;
					wchar_t frombuf[STRING_SIZE+1];
					
					tobuf[string_length(tobuf) + 1] = 0;
					
					os_zero_memory(&shfileop,sizeof(SHFILEOPSTRUCT));
					
					string_copy(frombuf,_viv_current_fd->cFileName);
					frombuf[string_length(frombuf) + 1] = 0;
					
					shfileop.hwnd = _viv_hwnd;
					shfileop.wFunc = command_id == VIV_ID_EDIT_COPY_TO ? FO_COPY : FO_MOVE;
					shfileop.pFrom = frombuf;
					shfileop.pTo = tobuf;
					shfileop.fFlags = FOF_ALLOWUNDO;
					
					SHFileOperation(&shfileop);
				}
			}
				
			break;
		}
	}
}

static void _viv_exit(void)
{
	_viv_cancel_load(FALSE);
	config_save_settings(config_appdata);
	PostQuitMessage(0);
}

// Minimal mode still needs an actionable empty/error state.
static int _viv_empty_can_open(void)
{
    return !_viv_frame_count &&
        (!_viv_load_image_thread || _viv_load_is_preload || _viv_load_failed || _viv_file_not_found);
}

static RECT _viv_empty_open_rect(void)
{
    RECT r; int width, height, button_width;
    _viv_viewport_rect(&r);
    width = r.right - r.left;
    height = r.bottom - r.top;
    button_width = width < 260 ? width - 32 : 220;
    if(button_width < 32) button_width = 32;
    r.left += (width - button_width) / 2;
    r.right = r.left + button_width;
    r.top += height / 2 - 22;
    r.bottom = r.top + 44;
    return r;
}

static RECT _viv_empty_format_rect(void)
{
    RECT r=_viv_empty_open_rect();int bottom=r.bottom;
    r.top=bottom+MulDiv(108,os_logical_high,96);r.bottom=r.top+MulDiv(28,os_logical_high,96);
    return r;
}

static void _viv_paint_empty(HDC dc)
{
    RECT button = _viv_empty_open_rect(), text;
    COLORREF bg = _viv_exif_background();
    HFONT ui_font=fyto_caption_create_font(os_logical_high);
    HGDIOBJ font = SelectObject(dc, ui_font?ui_font:GetStockObject(DEFAULT_GUI_FONT));
    const wchar_t *message;
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, ui_text(bg));
    if(_viv_empty_can_open())
    {
        ui_fill(dc, &button, ui_mix(bg, 12));
        DrawTextW(dc, config_language ? L"打开图片" : L"Open image", -1,
            &button, DT_CENTER|DT_VCENTER|DT_SINGLELINE);
        text = button; text.top = button.bottom + MulDiv(14,os_logical_high,96); text.bottom = text.top + MulDiv(96,os_logical_high,96);
        text.left -= 70; text.right += 70;
        message = config_language ? L"拖入图片，或按 Ctrl+O 打开\n按 1 显示/隐藏菜单栏\n按 A 显示/隐藏 EXIF 信息\nEsc 退出" :
            L"Drop an image here, or press Ctrl+O\n1: show/hide menus\nA: show/hide EXIF info\nEsc: exit";
        {
            const wchar_t *line=message,*end; RECT row=text;
            int line_height=MulDiv(18,os_logical_high,96);
            for(;;) {
                end=wcschr(line,L'\n');row.bottom=row.top+line_height;
                DrawTextW(dc,line,end?(int)(end-line):-1,&row,DT_CENTER|DT_VCENTER|DT_SINGLELINE|DT_NOPREFIX);
                if(!end)break;
                line=end+1;row.top+=line_height;
            }
        }
    }
    if(_viv_empty_can_open() && fyto_offer_formats){
        RECT choice=_viv_empty_format_rect();
        ui_fill(dc,&choice,ui_mix(bg,8));
        DrawTextW(dc,config_language?L"设置默认图片格式":L"Set default image formats",-1,&choice,DT_CENTER|DT_VCENTER|DT_SINGLELINE);
    }
    text = button; text.top -= 56; text.bottom = button.top - 10;
    text.left -= 70; text.right += 70;
    if(_viv_file_not_found)
        message = config_language ? L"找不到图片文件，请重新选择。" : L"Image file not found. Choose another file.";
    else if(_viv_load_failed)
        message = config_language ? L"无法读取这张图片，请检查文件或选择其他图片。" : L"Unable to read this image. Choose another file.";
    else if(!_viv_empty_can_open())
        message = config_language ? L"正在读取图片…" : L"Loading image...";
    else
        message = NULL;
    if(message)DrawTextW(dc, message, -1, &text, DT_CENTER|DT_WORDBREAK|DT_NOPREFIX);
    SelectObject(dc, font);
    if(ui_font)DeleteObject(ui_font);
}

static LRESULT CALLBACK _viv_proc_inner(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
    if(msg==FYTO_DETAIL_ACTION_EXECUTE){
        if((unsigned)lParam==_viv_detail_generation && _viv_same_image(&_viv_requested_fd,&_viv_detail_fd))
            _viv_command((int)wParam);
        return 0;
    }
    if(msg==WM_DESTROY)_viv_drop_detail_actions();
if(fyto_hover_input(hwnd,msg,wParam,lParam))return 0;
if(fyto_window_drag(hwnd,msg,wParam,lParam))return 0;
if(msg==WM_NCLBUTTONDOWN && wParam==FYTO_TITLE_PIN_HIT){
    PostMessage(hwnd,WM_COMMAND,VIV_ID_VIEW_ONTOP_ALWAYS,0);
    return 0;
}
if(msg==WM_SETCURSOR && LOWORD(lParam)==FYTO_TITLE_PIN_HIT){
    SetCursor(LoadCursor(NULL,IDC_HAND));
    return TRUE;
}
if(msg==WM_NCLBUTTONDOWN && config_show_caption){if(_viv_is_fullscreen && wParam==HTMAXBUTTON){_viv_toggle_fullscreen();return 0;}if(wParam==HTMENU){title_popup(hwnd,lParam);return 0;}if(wParam==HTCLOSE || wParam==HTMAXBUTTON || wParam==HTMINBUTTON){PostMessage(hwnd,WM_SYSCOMMAND,wParam==HTCLOSE?SC_CLOSE:wParam==HTMINBUTTON?SC_MINIMIZE:IsZoomed(hwnd)?SC_RESTORE:SC_MAXIMIZE,0);return 0;}}
	switch (msg) 
	{
        case FYTO_REFIT_WINDOW:
            _viv_fit_image_window();return 0;
        case FYTO_NAVIGATION_CONTINUE:
            _viv_replay_directory_navigation(FALSE);
            return 0;
        case FYTO_DIRECTORY_READY:
            if (_viv_directory_scan)
            {
                _viv_directory_t *scan = _viv_directory_scan;
                _viv_directory_scan = NULL;
                if (scan->cancelled)
                    _viv_free_directory(scan);
                else
                {
                    /* Size and last-write time do not identify replaced files:
                       editors can preserve both. A signalled directory watcher
                       invalidates every rendered/preloaded copy before replaying
                       navigation against the new snapshot. Keep the visible
                       current frame until the new target has been decoded. */
                    if (_viv_directory_cache && _viv_directory_changed(_viv_directory_cache))
                    {
                        _viv_clear_loading_preload();
                        _viv_clear_preload();
                        _viv_clear_last();
                        _viv_render_cache_clear();
                    }
                    _viv_free_directory(_viv_directory_cache);
                    _viv_directory_cache = scan;
                    if (!scan->ready)
                    {
                        _viv_directory_step_count = 0;
                        return 0;
                    }
                }
                _viv_replay_directory_navigation(TRUE);
                if (!_viv_directory_step_count && !_viv_directory_scan &&
                    (!_viv_directory_cache || !_viv_directory_changed(_viv_directory_cache)))
                    _viv_preload_next();
            }
            return 0;
        case WM_DISPLAYCHANGE:
            PostMessage(hwnd,FYTO_REFIT_WINDOW,0,0);break;
        case WM_SETTINGCHANGE:
            if(wParam==SPI_SETWORKAREA)PostMessage(hwnd,FYTO_REFIT_WINDOW,0,0);break;
        case 0x02E0: /* WM_DPICHANGED */
        {
            RECT target=*(const RECT *)lParam, before;
            UINT flags=SWP_NOZORDER|SWP_NOACTIVATE|SWP_FRAMECHANGED;
            BYTE was_fitting=_viv_fitting_window;
            BOOL moved_without_resizing;

            GetWindowRect(hwnd,&before);
            moved_without_resizing=_viv_in_sizemove &&
                before.right-before.left==_viv_move_start_rect.right-_viv_move_start_rect.left &&
                before.bottom-before.top==_viv_move_start_rect.bottom-_viv_move_start_rect.top;
            os_logical_wide=LOWORD(wParam);
            os_logical_high=HIWORD(wParam);
            if (_viv_is_fullscreen)
            {
                MONITORINFO monitor={sizeof(monitor)};
                if (GetMonitorInfo(MonitorFromRect(&target,MONITOR_DEFAULTTONEAREST),&monitor))
                    target=monitor.rcMonitor;
            }
            else if (IsZoomed(hwnd) || _viv_window_arranged(hwnd))
                flags|=SWP_NOMOVE|SWP_NOSIZE;

            _viv_fitting_window=1;
            SetWindowPos(hwnd,NULL,target.left,target.top,target.right-target.left,target.bottom-target.top,flags);
            if (moved_without_resizing)GetWindowRect(hwnd,&_viv_move_start_rect);
            if (_viv_hwnd)_viv_on_size();
            _viv_fitting_window=was_fitting;
            RedrawWindow(hwnd,NULL,NULL,RDW_INVALIDATE|RDW_FRAME|RDW_ALLCHILDREN);
            if (!_viv_in_sizemove)PostMessage(hwnd,FYTO_REFIT_WINDOW,0,0);
            return 0;
        }
        case WM_NCCALCSIZE:
        {
            RECT *client=wParam?&((NCCALCSIZE_PARAMS *)lParam)->rgrc[0]:(RECT *)lParam;
            RECT window=*client;
            if(!_viv_is_fullscreen && IsZoomed(hwnd)) {
                MONITORINFO mi;mi.cbSize=sizeof(mi);
                if(GetMonitorInfo(MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST),&mi))
                    IntersectRect(client,&window,&mi.rcWork);
            }
            // Only the merged title row occupies non-client space.
            client->top+=title_height();
            if (wParam && _viv_changing_frame)
            {
                NCCALCSIZE_PARAMS *params=(NCCALCSIZE_PARAMS *)lParam;
                RECT preserved;
                // Keep the overlapping pixels at their old screen coordinates.
                if (IntersectRect(&preserved,client,&params->rgrc[2]))
                {
                    params->rgrc[1]=params->rgrc[2]=preserved;
                    return WVR_VALIDRECTS;
                }
            }
            return 0;
        }
        // The title row paints the menu labels. Never let the native menu bar
        // paint hover text into the client area beneath that row.
        case WM_NCMOUSEMOVE:
            if(config_show_caption && wParam==HTMENU) {
                TRACKMOUSEEVENT tme; tme.cbSize=sizeof(tme);
                tme.dwFlags=TME_LEAVE|TME_NONCLIENT; tme.hwndTrack=hwnd; tme.dwHoverTime=0;
                TrackMouseEvent(&tme); return 0;
            }
            break;
        case WM_NCMOUSELEAVE:
            title_paint(hwnd); return 0;
        case WM_EXITMENULOOP:
            RedrawWindow(hwnd,NULL,NULL,RDW_FRAME|RDW_INVALIDATE|RDW_ALLCHILDREN); return 0;
        case WM_NCPAINT:
            if (_viv_changing_frame)return 0;
            if (!_viv_is_fullscreen || config_show_caption){title_paint(hwnd);return 0;}
            break;
        case WM_NCACTIVATE:
            if (_viv_changing_frame)return TRUE;
            if (!_viv_is_fullscreen || config_show_caption){title_paint(hwnd);return TRUE;}
            break;
        case 0x00ae:case 0x00af:if(!_viv_is_fullscreen)return 0;break;

        case WM_SETTEXT:
        {
            BOOL was_deferred = title_deferred;
            LRESULT result;
            title_deferred = TRUE;
            result = DefWindowProc(hwnd,msg,wParam,lParam);
            title_deferred = was_deferred;
            if (result) title_paint(hwnd);
            return result;
        }
        case WM_KEYDOWN:if(wParam==VK_ESCAPE){PostMessage(hwnd,WM_CLOSE,0,0);return 0;}break;
	
        case WM_NCHITTEST:
        {
            RECT r;POINT screen,client;int hit;
            screen.x=GET_X_LPARAM(lParam);screen.y=GET_Y_LPARAM(lParam);
            client=screen;ScreenToClient(hwnd,&client);
            if(fyto_hover_command(client))return HTCLIENT;
            GetWindowRect(hwnd,&r);
            hit=fyto_resize_hit(&r,screen,max(2,MulDiv(5,os_logical_high,96)),max(8,MulDiv(16,os_logical_high,96)));
            if(fyto_is_resize_hit(hit))return hit;
            if(config_show_caption){hit=title_hit(hwnd,lParam);if(hit)return hit;}
            if(!config_show_caption && (GetKeyState(VK_MENU)&0x8000))return HTCAPTION;
            if(!config_show_caption && !_viv_frame_count && screen.y<r.top+MulDiv(28,os_logical_high,96))return HTCAPTION;
            return HTCLIENT;
        }

		case WM_NCLBUTTONDOWN:
			
			if (config_toolbar_move_window)
			{
				if (wParam == HTMENU)
				{
					HMENU hmenu;
					
					hmenu = GetMenu(hwnd);
					
					if (hmenu)
					{
						POINT pt;
						
						pt.x = GET_X_LPARAM(lParam);
						pt.y = GET_Y_LPARAM(lParam);
						
						if (MenuItemFromPoint(hwnd,hmenu,pt) == -1)
						{
							_viv_start_move_window();
							
							return 0;
						}
					}
				}
			}

			if (!_viv_is_fullscreen)
			{
				if (!config_show_thickframe)
				{
					DWORD flag;
					
					flag = 0;
					
					switch(wParam)
					{
						case HTTOP:
							flag = WMSZ_TOP;
							break;
						case HTTOPLEFT:
							flag = WMSZ_TOPLEFT;
							break;
						case HTTOPRIGHT:
							flag = WMSZ_TOPRIGHT;
							break;
						case HTLEFT:
							flag = WMSZ_LEFT;
							break;
						case HTRIGHT:
							flag = WMSZ_RIGHT;
							break;
						case HTBOTTOM:
							flag = WMSZ_BOTTOM;
							break;
						case HTBOTTOMLEFT:
							flag = WMSZ_BOTTOMLEFT;
							break;
						case HTBOTTOMRIGHT:
							flag = WMSZ_BOTTOMRIGHT;
							break;							
					}

					if (flag)
					{					
			            PostMessage(hwnd,WM_SYSCOMMAND,(SC_SIZE | flag),lParam);
			            return 0;
					}
				}
			}
			
			break;
		
		case WM_DESTROY:
			// don't free the menu again.
			_viv_hmenu = 0;
			_viv_render_cache_clear();
			break;
			
		case WM_QUERYENDSESSION:
			return TRUE;

		case WM_ENDSESSION:
			if (wParam)
			{
				// save settings on logout.
				config_save_settings(config_appdata);
			}
			return 0;
			
		case _VIV_WM_RETRY_RANDOM_EVERYTHING_SEARCH:
			_viv_send_random_everything_search();
			break;
			
		case _VIV_WM_REPLY:
		{
			_viv_reply_t *e;
			
			EnterCriticalSection(&_viv_cs);
			e = _viv_reply_start;
			_viv_reply_start = 0;
			_viv_reply_last = 0;
			LeaveCriticalSection(&_viv_cs);
			
			while(e)
			{
				_viv_reply_t *next_e;
				
				next_e = e->next;
                if (e->job != _viv_active_load)
                {
                    if (e->job == _viv_retired_load &&
                        (e->type == _VIV_REPLY_LOAD_IMAGE_COMPLETE || e->type == _VIV_REPLY_LOAD_IMAGE_FAILED))
                    {
                        _viv_release_load(_viv_retired_load);
                        _viv_retired_load = NULL;
                        if (!_viv_open_pending_load() && !_viv_active_load)
                            _viv_preload_next();
                    }
                    _viv_reply_free(e);
                    e = next_e;
                    continue;
                }

				switch(e->type)
				{
					case _VIV_REPLY_LOAD_IMAGE_COMPLETE:
					case _VIV_REPLY_LOAD_IMAGE_FAILED:
					
						{
							int allow_preload_next;

                            if (_viv_active_load->preview_only)
                            {
                                WIN32_FIND_DATA file = *_viv_load_fd;
                                if (_viv_active_load->prefetch_skipped && !_viv_load_image_terminate)
                                    _viv_skipped_prefetch_fd = file;
                                BOOL selected = !_viv_load_image_terminate &&
                                    _viv_same_image(&file, &_viv_requested_fd);
                                _viv_release_load(_viv_active_load);
                                _viv_active_load = NULL;
                                if (selected || _viv_load_image_terminate || !_viv_preload_preview.hbitmap)
                                {
                                    _viv_clear_preload();
                                    _viv_load_is_preload = 0;
                                }
                                else
                                    _viv_preload_state = 1;
                                if (!_viv_open_pending_load())
                                {
                                    if (selected && !(_viv_preview.defer_detail && _viv_same_image(_viv_frame_fd, &file)))
                                        _viv_open(&file, 0);
                                    else if (selected || _viv_preview.defer_detail)
                                        _viv_preload_next();
                                }
                                _viv_status_update();
                                break;
                            }

							allow_preload_next = 0;

							if(e->type==_VIV_REPLY_LOAD_IMAGE_FAILED && _viv_detail_required(_viv_load_fd))_viv_drop_detail_actions();
							debug_printf((e->type == _VIV_REPLY_LOAD_IMAGE_FAILED) ? "_VIV_REPLY_LOAD_IMAGE_FAILED\n" : "_VIV_REPLY_LOAD_IMAGE_COMPLETE\n");
							
							if (_viv_load_image_terminate)
							{
		debug_printf("LOADED/FAILED TERMINATE\n");
								// do nothing.
								// let terminator handle it.
							}
							else
							{
								if (_viv_load_is_preload)
								{
									if (e->type == _VIV_REPLY_LOAD_IMAGE_FAILED)
									{
										if (_viv_should_activate_preload_on_load)
										{
											// preload next below..
											allow_preload_next = 1;

											_viv_load_failed = 1;
											_viv_clear();
											_viv_start_first_frame();
											_viv_process_pending_clear();

											// we update status below.
										}

										_viv_preload_state = 2;
									}
									else
									{
										if (_viv_should_activate_preload_on_load)
										{
											// preload next below..
											allow_preload_next = 1;
											
											_viv_activate_preload();
										}

										_viv_preload_state = 1;

										// we update status below.
									}
								}
								else
								{
									allow_preload_next = 1;
									
									if (e->type == _VIV_REPLY_LOAD_IMAGE_FAILED)
									{
										_viv_load_failed = 1;
										_viv_clear();
										_viv_start_first_frame();
										_viv_process_pending_clear();

										// we update status below.
									}
								}
							}
							
                            _viv_release_load(_viv_active_load);
                            _viv_active_load = NULL;
                            _viv_open_pending_load();

							_viv_status_update();
							_viv_toolbar_update_buttons();
							
							// preload next
							/* A completed prefetch must not start another prefetch of
							   the same neighbour just because a detail decode is
							   pending: that only repeats work and replaces the
							   display bitmap with an identical one. */
							if (allow_preload_next ||
								(_viv_preview.defer_detail && !_viv_load_is_preload))
							{
								_viv_preload_next();
							}
						}
							
						break;
										
                    case _VIV_REPLY_LOAD_IMAGE_PREVIEW:
                    {
                        _viv_preview_t *preview = (_viv_preview_t *)(e + 1);
                        if (!_viv_load_image_terminate)
                        {
                            if (_viv_load_is_preload && !_viv_should_activate_preload_on_load)
                            {
                                _viv_preload_preview = *preview;
                                preview->hbitmap = NULL;
                            }
                            else if (string_compare(_viv_load_fd->cFileName, _viv_requested_fd.cFileName) == 0)
                            {
                                if (preview->display && !_viv_preview_matches_fit(preview))
                                {
                                    /* Rendered for a window size that no longer
                                       holds: let the load finish and fall back to
                                       a full decode instead of showing it. */
                                }
                                else
                                {
                                    _viv_load_is_preload = 0;
                                    _viv_should_activate_preload_on_load = 0;
                                    _viv_clear_preload();
                                    _viv_show_preview(preview, _viv_load_fd);
                                }
                            }
                        }
                        break;
                    }

					case _VIV_REPLY_LOAD_IMAGE_FIRST_FRAME:
						
						{
							_viv_reply_load_image_first_frame_t *first_frame;

							debug_printf("_VIV_REPLY_LOAD_IMAGE_FIRST_FRAME is preload %d activate %d\n",_viv_load_is_preload,_viv_should_activate_preload_on_load);
							
							first_frame = (_viv_reply_load_image_first_frame_t *)(e + 1);
							
							// always show the first frame.
							// if we check for the terminate flag and hold down right, we might never see an image.
							// 
							// make sure we terminate the preload, otherwise it might get shown unexpectedly.
							
							if ((_viv_load_image_terminate) && (!_viv_load_image_allow_draw) && (!((_viv_load_is_preload) && (_viv_should_activate_preload_on_load))))
							{
		debug_printf("FIRST FRAME TERMINATE\n");
								if (first_frame->frame.hbitmap)
								{
									DeleteObject(first_frame->frame.hbitmap);
									
									first_frame->frame.hbitmap = NULL;
								}
								
								if (first_frame->frame.mipmap)
								{
									_viv_mipmap_free(first_frame->frame.mipmap);
									
									first_frame->frame.mipmap = NULL;
								}
							}
							else
							{
								if ((_viv_load_is_preload) && (_viv_should_activate_preload_on_load))
								{
									// _viv_should_activate_preload_on_load was set to 1 AFTER we started loading and before the first frame loaded.
									// just load as normal..
									_viv_load_is_preload = 0;
									_viv_status_update();
								}
								
								_viv_load_frame_count = 1;
								
								if (_viv_load_is_preload)
								{
                                    if (!_viv_cache_image_fits(first_frame->wide, first_frame->high, first_frame->frame_count) ||
                                        !_viv_cache_reserve(_viv_frame_chain_bytes(first_frame->wide, first_frame->high, first_frame->frame_count)))
                                    {
                                        _viv_clear_preload();
                                        _viv_cancel_load(FALSE);
                                        break;
                                    }
									_viv_clear_preload_frames();

									_viv_preload_image_wide = first_frame->wide;
									_viv_preload_image_high = first_frame->high;
									_viv_preload_frame_count = first_frame->frame_count;

									// allocate hbitmaps.
									_viv_preload_frames = (_viv_frame_t *)mem_alloc(sizeof(_viv_frame_t) * _viv_preload_frame_count);
									_viv_preload_frames[0] = first_frame->frame;

									first_frame->frame.hbitmap = 0;
									first_frame->frame.mipmap = NULL;
									_viv_preload_frame_loaded_count = 1;
									
									_viv_status_update();
								}
								else
								{
                                    BOOL replace_preview = _viv_preview.hbitmap &&
                                        _viv_image_wide == (int)first_frame->wide &&
                                        _viv_image_high == (int)first_frame->high &&
                                        string_compare(_viv_frame_fd->cFileName, _viv_load_fd->cFileName) == 0;
                                    /* Keep the picture that is already on screen when it
                                       is exactly the size we paint at: the frame is only
                                       needed for zoom/copy/print, and repainting it from a
                                       different source would make the picture wobble. */
                                    BOOL keep_display = replace_preview &&
                                        _viv_preview_matches_fit(&_viv_preview);
                                    if (keep_display)
                                    {
                                        _viv_preview.defer_detail = FALSE;
                                    }
                                    else if (replace_preview)
                                        _viv_clear_preview();
                                    else
                                    {
                                        viv_copy_current_image_to_last_image();
                                        _viv_clear();
                                    }

									_viv_image_wide = first_frame->wide;
									_viv_image_high = first_frame->high;
									_viv_frame_count = first_frame->frame_count;

									// allocate hbitmaps.
									_viv_frames = mem_alloc(sizeof(_viv_frame_t) * _viv_frame_count);
									_viv_frames[0] = first_frame->frame;
									os_copy_memory(_viv_frame_fd,_viv_load_fd,sizeof(WIN32_FIND_DATA));

									first_frame->frame.hbitmap = 0;
									first_frame->frame.mipmap = NULL;
									_viv_frame_loaded_count = 1;
                                    _viv_complete_detail_actions();

                                    if (keep_display)
                                    {
                                        /* Nothing changed on screen; the status bar is
                                           refreshed when the load completes. */
                                    }
                                    else if (replace_preview)
                                    {
                                        _viv_status_update();
                                        InvalidateRect(_viv_hwnd, NULL, FALSE);
                                        UpdateWindow(_viv_hwnd);
                                    }
                                    else
                                        _viv_start_first_frame();
                                    _viv_process_pending_clear();
								}
							}
						}
						
						break;

					case _VIV_REPLY_LOAD_IMAGE_ADDITIONAL_FRAME:
						
						{
							_viv_frame_t *additional_frame;
							
							additional_frame = (_viv_frame_t *)(e + 1);
							
							debug_printf("_VIV_REPLY_LOAD_IMAGE_ADDITIONAL_FRAME %d preload %d activate %d\n",_viv_load_is_preload ? _viv_preload_frame_loaded_count : _viv_frame_loaded_count,_viv_load_is_preload,_viv_should_activate_preload_on_load);
							
							if ((_viv_load_image_terminate) && (!_viv_load_image_allow_draw) && (!((_viv_load_is_preload) && (_viv_should_activate_preload_on_load))))
							{
		debug_printf("ADDITIONAL FRAME TERMINATE\n");
								if (additional_frame->hbitmap)
								{
									DeleteObject(additional_frame->hbitmap);
									
									additional_frame->hbitmap = NULL;
								}
								
								if (additional_frame->mipmap)
								{
									_viv_mipmap_free(additional_frame->mipmap);
									
									additional_frame->mipmap = NULL;
								}
							}
							else
							{
								if ((_viv_load_is_preload) && (_viv_should_activate_preload_on_load))
								{
									// _viv_should_activate_preload_on_load was set to 1 AFTER we started loading and before the first frame loaded.
									// just load as normal..
									_viv_load_is_preload = 0;
									_viv_activate_preload();
									_viv_status_update();
								}
								
								if (_viv_load_is_preload)
								{
									// we could have been cleared.
									if (_viv_preload_frames)
									{
										_viv_preload_frames[_viv_preload_frame_loaded_count] = *additional_frame;
										
										_viv_preload_frame_loaded_count++;
										
										additional_frame->hbitmap = 0;
										additional_frame->mipmap = 0;
									}
								}
								else
								{
									// we could have been cleared.
									if (_viv_frames)
									{
										// make sure we check the frame count too
										// incase we get an event from an old load.
										if (_viv_frame_loaded_count < _viv_frame_count)
										{
											_viv_frames[_viv_frame_loaded_count] = *additional_frame;
											
											_viv_frame_loaded_count++;
											
											((_viv_frame_t *)(e + 1))->hbitmap = 0;
											((_viv_frame_t *)(e + 1))->mipmap = 0;
										}
									}
								}
								
								_viv_load_frame_count++;
							}
						}
						
						break;
				}

				_viv_reply_free(e);
				
				e = next_e;
			}
            _viv_finish_directory_navigation();
			
			break;
		}
			
		case WM_INITMENU:
		{	
			HMENU hmenu;

			hmenu = GetMenu(hwnd);

			_viv_check_menus(hmenu);
			
			break;
		}

		case WM_DROPFILES:
		{
			wchar_t filename[STRING_SIZE];
			DWORD count;
			int is_shift;
			
			if (_viv_random)
			{
				mem_free(_viv_random);
				
				_viv_random = 0;
			}
			
			is_shift = (GetKeyState(VK_SHIFT) < 0);
			if (is_shift)
			{
				// add current?
				_viv_playlist_add_current_if_empty();
			}
			else
			{
				_viv_playlist_clearall();
			}
			
			count = DragQueryFile((HDROP)wParam,0xFFFFFFFF,0,0);
			
			if ((count >= 2) || (is_shift))
			{
				DWORD i;
				
				for(i=0;i<count;i++)
				{
					DragQueryFile((HDROP)wParam,i,filename,STRING_SIZE);
				
					_viv_playlist_add_filename(filename);
				}
			
				if (!is_shift)
				{
					_viv_home(0,0);
				}
			}
			else
			if (count == 1)
			{
				DragQueryFile((HDROP)wParam,0,filename,STRING_SIZE);
			
				_viv_open_from_filename(filename);
			}
			
			SetForegroundWindow(hwnd);
			
			break;
		}
			
		case WM_TIMER:
			
			switch(wParam)
			{


				case VIV_ID_STATUS_TEMP_TEXT_TIMER:
					_viv_status_set_temp_text(0);
					break;

				case VIV_ID_SLIDESHOW_TIMER:

					if (_viv_is_slideshow)
					{
						if (config_loop_animations_once)
						{
							if (_viv_frame_count > 1)
							{
								if (!_viv_frame_looped)
								{
									_viv_is_slideshow_timeup = 1;
								
									break;
								}
							}
						}
						
						_viv_next(0,0,0,0);
					}
					
					break;
					
				case VIV_ID_HIDE_CURSOR_TIMER:
					if (_viv_is_hide_cursor_timer)
					{
						if (!_viv_should_show_cursor())
						{
							_viv_hide_cursor();
						}
					}
					break;
					
				case VIV_ID_ANIMATION_TIMER:
				{
					if ((_viv_is_animation_timer) && (_viv_frame_count))
					{
						VIV_UINT64 elapsed;
						VIV_UINT64 tick;
						int invalidate;
						VIV_UINT64 freq;
						
						invalidate = 0;
						
						tick = os_get_tick_count();
						freq = os_get_tick_freq();
						
						elapsed = tick - _viv_animation_timer_tick_start;
						_viv_animation_timer_tick_start = tick;
						
						// what happened?
						// don't elapse more than one second at a time.
						if (elapsed > freq)
						{
							elapsed = freq;
						}
						
						if (_viv_animation_play)
						{
							DWORD frames_skipped;
//debug_printf("%p %p\n",_viv_timer_tick,elapsed)							;
							
							_viv_timer_tick += elapsed;
							
							frames_skipped = 0;
							
							for(;;)
							{
								DWORD delay;
								VIV_UINT64 performance_counter_delay;

								delay = _viv_frames[_viv_frame_position].delay * (1.0f/_viv_animation_rates[_viv_animation_rate_pos]);
								
								if (!delay)
								{
									delay = 1;
								}
								
								performance_counter_delay = (delay * freq) / 1000;

								// debug_printf("delay %d\n",delay);
				
								if (_viv_timer_tick >= performance_counter_delay)
								{
									//debug_printf("%d %d error %d %d\n",(DWORD)_viv_timer_tick,(DWORD)freq,(DWORD)(_viv_timer_tick - performance_counter_delay),(DWORD)(((_viv_timer_tick - performance_counter_delay) * 1000) / freq));
									
									if (_viv_frame_loaded_count != _viv_frame_count)
									{
										if (_viv_frame_position + 1 >= _viv_frame_loaded_count)
										{	
											// ignore this tick
											frames_skipped++;
											_viv_timer_tick = 0;
											break;
										}
									}
								
									_viv_frame_position++;
									if (_viv_frame_position == _viv_frame_count)
									{
										_viv_frame_looped = 1;
										_viv_frame_position = 0;

										if (config_loop_animations_once)
										{
											if (_viv_is_slideshow_timeup)
											{
												_viv_next(0,1,0,0);
												
												break;
											}
										}
									}

									if (invalidate)
									{
										frames_skipped++;
									}
									
									invalidate = 1;

									_viv_timer_tick -= performance_counter_delay;
								}
								else
								{
									break;
								}
							}
							
							if (frames_skipped)
							{
								debug_printf("frames skipped %d\n",frames_skipped);
							}
						}					
						
//debug_printf("_viv_frame_position %u\n",_viv_frame_position);
						if (invalidate)
						{
							_viv_update_src_pixel(1,0);
							_viv_status_update();
							InvalidateRect(hwnd,0,FALSE);
							
							if (_viv_is_animation_paint)
							{
								debug_printf("paint frame dropped\n");
							}
							
							_viv_is_animation_paint = 1;
							//UpdateWindow(hwnd);
						}
					}
					
					_viv_is_animation_timer_event = 0;

					break;
				}
			}
			
			break;
			
		case WM_LBUTTONDBLCLK:

			_viv_show_cursor();
			_viv_update_show_cursor();

			// 0 = scroll, 1 = play/pause slideshow, 2 = play/pause animation, 3=zoom in, 4=next, 5=1:1 scroll
			switch(config_left_click_action)
			{
				case 0:
				case 1:
				case 2:
				case 5:
				case 6:
					_viv_toggle_fullscreen();
					break;

				default:
					_viv_do_left_click_action(config_left_click_action);
					break;
			}
			break;
			
		case WM_LBUTTONDOWN:
            if(fyto_image_body_drag(hwnd,wParam,lParam))return 0;
            if(_viv_empty_can_open())
            {
                RECT button = _viv_empty_open_rect();
                POINT point; point.x = GET_X_LPARAM(lParam); point.y = GET_Y_LPARAM(lParam);
                if(fyto_offer_formats){
                    RECT choice=_viv_empty_format_rect();
                    if(PtInRect(&choice,point)){PostMessage(hwnd,WM_COMMAND,60003,0);return 0;}
                }
                if(PtInRect(&button,point))
                {
                    PostMessage(hwnd,WM_COMMAND,VIV_ID_FILE_OPEN_FILE,0);
                    return 0;
                }
            }
		
			_viv_show_cursor();
			_viv_update_show_cursor();
			
			_viv_do_left_click_action(config_left_click_action);
		
			break;
			
		case WM_MBUTTONDOWN:
		case WM_MBUTTONDBLCLK:
			_viv_middle_click_pending = config_middle_click_action == 1;
			if (_viv_doing == _VIV_DOING_NOTHING)
			{
				SetCapture(hwnd);
				_viv_doing = _VIV_DOING_MSCROLL;
				_viv_doing_x = GET_X_LPARAM(lParam);
				_viv_doing_y = GET_Y_LPARAM(lParam);
				{
					POINT pt;
					GetCursorPos(&pt);
					
					_viv_mdoing_x = pt.x;
					_viv_mdoing_y = pt.y;
				}
				ShowCursor(FALSE);
			}
			break;
			
		case WM_RBUTTONDOWN:
		case WM_RBUTTONDBLCLK:

			switch(config_right_click_action)
			{
				case 1:
					_viv_zoom_in(1,1,GET_X_LPARAM(lParam),GET_Y_LPARAM(lParam));
					return 0;

				case 2:
					_viv_next(1,1,0,0);
					return 0;
			}

			break;		
			
		case WM_RBUTTONUP:

			switch(config_right_click_action)
			{
				case 1:
					return 0;

				case 2:
					return 0;
			}

			break;
			
        case WM_MEASUREITEM:
            if(fyto_measure_menu(hwnd,(MEASUREITEMSTRUCT *)lParam))return TRUE;
            break;
        case WM_DRAWITEM:
            if(fyto_draw_menu((DRAWITEMSTRUCT *)lParam))return TRUE;
            break;
        case WM_MENUCHAR:
            if(fyto_menu_font)return fyto_menu_mnemonic((HMENU)lParam,LOWORD(wParam));
            break;

		case WM_CONTEXTMENU:
		{
			HMENU hmenu;
			UINT command;
			POINT pt;
			DWORD tpm_flags;
			
			tpm_flags = 0;
			
			pt.x = GET_X_LPARAM(lParam);
			pt.y = GET_Y_LPARAM(lParam);
			
			if ((pt.x == -1) && (pt.y == -1))
			{
				RECT rect;
				
				GetWindowRect(hwnd,&rect);
				
				pt.x = (rect.right + rect.left) / 2;
				pt.y = (rect.bottom + rect.top) / 2;
				
				tpm_flags |= TPM_VCENTERALIGN | TPM_CENTERALIGN;
			}
			
			hmenu = CreatePopupMenu();
            {
                int command = fyto_toggle_mode_command();
                const wchar_t *label = command==VIV_ID_VIEW_PRESET_1
                    ? (config_language?L"切换极简模式\t1":L"Switch to Minimal Mode\t1")
                    : (config_language?L"切换标准模式\t1":L"Switch to Standard Mode\t1");
                AppendMenuW(hmenu,MF_STRING,command,label);
                AppendMenuW(hmenu,MF_SEPARATOR,0,NULL);
            }
			
			{
				int i;
				HMENU submenu;
				HMENU curmenu;
				WORD submenuid;
				int was_seperator;
				
				submenuid = 0;
				curmenu = hmenu;
				was_seperator = 1;
				
				for(i=0;i<_VIV_CONEXT_MENU_ITEM_COUNT;i++)
				{
					if (_viv_context_menu_items[i] > _VIV_MENU_COUNT)
					{
						switch (_viv_context_menu_items[i])
						{
							case VIV_ID_FILE_PREVIEW:
								// this doesn't exist on Windows 8 or later.
								if (os_is_windows_8_or_later())
								{
									continue;
								}
								break;
						}
						
						if ((_viv_context_menu_items[i] != VIV_ID_VIEW_MENU) || (!config_show_menu))
						{
							int command_index;
							
							command_index = _viv_command_index_from_command_id(_viv_context_menu_items[i]);
							
							// its a command
							if (command_index != -1)
							{
								int key_command_index;
								wchar_t text_wbuf[STRING_SIZE];
								wchar_t key_text[STRING_SIZE];
								
								key_command_index = command_index;
								
								switch(_viv_commands[command_index].command_id)
								{
									case VIV_ID_SLIDESHOW_PAUSE:
										string_copy_utf8(text_wbuf,l10n_text("Slideshow Play/Pause"));
										break;
										
									default:
										string_copy_utf8(text_wbuf,l10n_text(_viv_commands[command_index].name));
										break;
										
								}
								
								switch (_viv_commands[command_index].command_id)
								{
									
									case VIV_ID_FILE_DELETE:
										key_command_index = _viv_command_index_from_command_id(VIV_ID_FILE_DELETE_RECYCLE);
										break;
										
								}

								if (key_command_index >= 0)
								{
									if (_viv_key_list->start[key_command_index])
									{
										_viv_get_key_text(key_text,_viv_key_list->start[key_command_index]->key);
										
										string_cat_utf8(text_wbuf,(const utf8_t *)"\t");
										string_cat(text_wbuf,key_text);
									}
								}
									
								AppendMenu(curmenu,_viv_commands[command_index].flags & (~(MF_DELETE|MF_OWNERDRAW)),_viv_commands[command_index].command_id,text_wbuf);
								was_seperator = 0;
							}
						}
					}
					else
					if (_viv_context_menu_items[i])
					{
						if (submenuid == _viv_context_menu_items[i])
						{
							// pop submenu
							curmenu = hmenu;
							submenuid = 0;
						}
						else
						{
							int command_index;
							
							command_index = _viv_command_index_from_command_id(_viv_context_menu_items[i]);
							if (command_index != -1)
							{
								wchar_t text_wbuf[STRING_SIZE];
								
								// push submenu
								switch(_viv_context_menu_items[i])
								{
									case _VIV_MENU_SLIDESHOW_RATE:
										string_copy_utf8(text_wbuf,l10n_text("Slideshow Rate"));
										break;
								
									default:
										string_copy_utf8(text_wbuf,l10n_text(_viv_commands[command_index].name));
										break;
								}
								
								submenuid = _viv_context_menu_items[i];
								submenu = CreatePopupMenu();
								AppendMenu(curmenu,MF_POPUP,(UINT_PTR)submenu,text_wbuf);
								curmenu = submenu;
								was_seperator = 0;
							}
						}
					}
					else
					{
						// seperator
						if (!was_seperator)
						{
							AppendMenu(curmenu,MF_SEPARATOR,0,0);

							was_seperator = 1;
						}
					}
				}
			}
	
			_viv_check_menus(hmenu);
			
			_viv_show_cursor();
			
			_viv_in_popup_menu = 1;
			
			command = fyto_track_popup(hwnd,hmenu,tpm_flags,pt.x,pt.y);

			// start the hide cursor timer again.
			_viv_in_popup_menu = 0;
			_viv_update_show_cursor();
			
			DestroyMenu(hmenu);
			if (command)PostMessage(hwnd,WM_COMMAND,command,0);
			break;
		}
			
		case WM_ACTIVATE:
			
			if (wParam == WA_INACTIVE)
			{
				if (!_viv_prevent_on_deactivate)
				{
					_viv_show_cursor();
				}
			}
			else
			{
				_viv_update_show_cursor();
			}
			break;
			
		case WM_MOUSELEAVE:
		
			_viv_is_tracking_mouse = 0;
			_viv_is_mouseover = 0;
			
			_viv_mousemove_x = -1;
			_viv_mousemove_y = -1;

			if ((-1 != _viv_src_pixel_x) || (-1 != _viv_src_pixel_y))
			{
				_viv_src_pixel_x = -1;
				_viv_src_pixel_y = -1;

				if (config_pixel_info)
				{
					_viv_status_update();
				}
			}
			
			_viv_show_cursor();
//			_viv_tooltip_hide();
			_viv_update_src_pixel(0,1);

			break;
			
		case WM_MOUSEMOVE:

			if (!_viv_is_tracking_mouse)
			{
				TRACKMOUSEEVENT tme;
				
				// ui must come first, as TrackMouseEvent can SEND WM_MOUSELEAVE
				_viv_is_tracking_mouse = 1;
				
				tme.cbSize = sizeof(TRACKMOUSEEVENT);
				tme.dwFlags = TME_LEAVE;
				tme.dwHoverTime = 0;
				tme.hwndTrack = hwnd;
				
				_TrackMouseEvent(&tme);
			}
			
			_viv_is_mouseover = 1;
							
			_viv_mousemove();
			
			switch(_viv_doing)
			{
				case _VIV_DOING_MSCROLL:

					{
						int mx;
						int my;
						POINT pt;
						GetCursorPos(&pt);

						if (_viv_middle_click_pending)
						{
							if (GET_X_LPARAM(lParam)-_viv_doing_x <= GetSystemMetrics(SM_CXDRAG) && _viv_doing_x-GET_X_LPARAM(lParam) <= GetSystemMetrics(SM_CXDRAG) && GET_Y_LPARAM(lParam)-_viv_doing_y <= GetSystemMetrics(SM_CYDRAG) && _viv_doing_y-GET_Y_LPARAM(lParam) <= GetSystemMetrics(SM_CYDRAG)) break;
							_viv_middle_click_pending = 0;
						}
						mx = _viv_mdoing_x - pt.x;
						my = _viv_mdoing_y - pt.y;
						
						if ((mx) || (my))
						{
							SetCursorPos(_viv_mdoing_x,_viv_mdoing_y);
						}
					}
					
					break;
			
				case _VIV_DOING_SCROLL:

					{
						int mx;
						int my;
						int x;
						int y;
						
						x = GET_X_LPARAM(lParam); 
						y = GET_Y_LPARAM(lParam); 

						mx = x - _viv_doing_x;
						my = y - _viv_doing_y;
						
						_viv_doing_x = x;
						_viv_doing_y = y;
					
						if ((mx) || (my))
						{
							_viv_view_scroll(mx,my);
		//					UpdateWindow(hwnd);
						}				
					}
					
					break;

				case _VIV_DOING_1TO1SCROLL:

					_viv_update_1to1_scroll(GET_X_LPARAM(lParam),GET_Y_LPARAM(lParam));
					
					break;					
			}
			
			_viv_update_src_pixel(0,1);
			
			break;
			
		case WM_MBUTTONUP:
		{
			int toggle = _viv_middle_click_pending && _viv_doing == _VIV_DOING_MSCROLL;
			_viv_middle_click_pending = 0;
			_viv_doing_cancel();
			if (toggle) _viv_toggle_fit_100();
			break;
		}

		case WM_LBUTTONUP:
		
			_viv_doing_cancel();
			
			break;
			
		case WM_MOUSEWHEEL:
		{
			_viv_do_mousewheel_action(_viv_get_current_key_mod_flags() == CONFIG_KEYFLAG_CTRL ? config_ctrl_mouse_wheel_action : config_mouse_wheel_action,GET_WHEEL_DELTA_WPARAM(wParam),GET_X_LPARAM(lParam),GET_Y_LPARAM(lParam));
			
			break;
		}
		
		case WM_COPYDATA:
		{
			COPYDATASTRUCT *cds;
				
			cds = (COPYDATASTRUCT *)lParam;

			switch(cds->dwData)
			{
				// execute command line options
				case _VIV_COPYDATA_COMMAND_LINE:
				{
					DWORD showcmd;
					const char *p;
					const char *e;
					wchar_t cl[STRING_SIZE];

					SetForegroundWindow(hwnd);
					
					p = (char *)cds->lpData;
					e = p + cds->cbData;
					
					// is there a show command ?
					if (e-p >= sizeof(DWORD))
					{
						wchar_t cwd[STRING_SIZE];
						
						showcmd = *(DWORD *)p;
						p += sizeof(DWORD);
						
						p = _viv_get_copydata_string(p,e,cl,STRING_SIZE);
						p = _viv_get_copydata_string(p,e,cwd,STRING_SIZE);
						
						debug_printf("set cwd %S\n",cwd);
						SetCurrentDirectory(cwd);
						
						_viv_process_command_line(cl);
						
						ShowWindow(hwnd,showcmd);
					}
										
					return 1;
				}
				
				// Everything reply
				case _VIV_COPYDATA_RANDOM_EVERYTHING_SEARCH:
				{
					EVERYTHING_IPC_ITEM2 *items;
					
					debug_printf("%d / %d results\n",((EVERYTHING_IPC_LIST2 *)cds->lpData)->numitems,((EVERYTHING_IPC_LIST2 *)cds->lpData)->totitems);
					
					items = (EVERYTHING_IPC_ITEM2 *)(((EVERYTHING_IPC_LIST2 *)cds->lpData) + 1);
					
					if (((EVERYTHING_IPC_LIST2 *)cds->lpData)->numitems)
					{
						if (items[0].flags & EVERYTHING_IPC_FOLDER)
						{
							// add this folder ?
//							_viv_playlist_add_path(full_path_and_filename);
						}
						else
						{
							DWORD filename_len;
							char *p;

							// EVERYTHING_IPC_QUERY2_REQUEST_FULL_PATH_AND_NAME
							p = ((char *)cds->lpData) + items[0].data_offset;
							
							filename_len = *(DWORD *)p;
							if (filename_len < MAX_PATH)
							{
								WIN32_FIND_DATA fd;

								p += sizeof(DWORD);
								
								os_zero_memory(&fd,sizeof(WIN32_FIND_DATA));
								
								os_copy_memory(fd.cFileName,(wchar_t *)p,filename_len * sizeof(wchar_t));
								fd.cFileName[filename_len] = 0;
								
								if (_viv_is_valid_filename(&fd))
								{
									p += (filename_len + 1) * sizeof(wchar_t);
									
									// EVERYTHING_IPC_QUERY2_REQUEST_SIZE	
									if (_viv_everything_request_flags & EVERYTHING_IPC_QUERY2_REQUEST_SIZE)
									{
										fd.nFileSizeLow = *(DWORD *)p;
										p += sizeof(DWORD);
										fd.nFileSizeHigh = *(DWORD *)p;
										p += sizeof(DWORD);
									}

									// EVERYTHING_IPC_QUERY2_REQUEST_DATE_CREATED
									if (_viv_everything_request_flags & EVERYTHING_IPC_QUERY2_REQUEST_DATE_CREATED)
									{
										fd.ftCreationTime.dwLowDateTime = *(DWORD *)p;
										p += sizeof(DWORD);
										fd.ftCreationTime.dwHighDateTime = *(DWORD *)p;
										p += sizeof(DWORD);
									}
									
									// EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED
									if (_viv_everything_request_flags & EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED)
									{
										fd.ftLastWriteTime.dwLowDateTime = *(DWORD *)p;
										p += sizeof(DWORD);
										fd.ftLastWriteTime.dwHighDateTime = *(DWORD *)p;
										p += sizeof(DWORD);
									}
									
									_viv_open(&fd,0);
								}
							}
						}
					}
					else
					if (((EVERYTHING_IPC_LIST2 *)cds->lpData)->totitems)
					{
						// our random index was too high, try again.
						_viv_random_tot_results = ((EVERYTHING_IPC_LIST2 *)cds->lpData)->totitems;

						PostMessage(hwnd,_VIV_WM_RETRY_RANDOM_EVERYTHING_SEARCH,0,0);
					}

					break;
				}

				// Everything reply
				case _VIV_COPYDATA_OPEN_EVERYTHING_SEARCH:
				case _VIV_COPYDATA_ADD_EVERYTHING_SEARCH:
				{
					DWORD i;
					EVERYTHING_IPC_ITEM2 *items;
					
					if (_viv_random)
					{
						mem_free(_viv_random);
						
						_viv_random = 0;
					}
					
					if (cds->dwData == _VIV_COPYDATA_OPEN_EVERYTHING_SEARCH)
					{
						_viv_playlist_clearall();
					}
					else
					{
						_viv_playlist_add_current_if_empty();
					}
					
					debug_printf("%d / %d results\n",((EVERYTHING_IPC_LIST2 *)cds->lpData)->numitems,((EVERYTHING_IPC_LIST2 *)cds->lpData)->totitems);
					
					items = (EVERYTHING_IPC_ITEM2 *)(((EVERYTHING_IPC_LIST2 *)cds->lpData) + 1);
					
					for(i=0;i<((EVERYTHING_IPC_LIST2 *)cds->lpData)->numitems;i++)
					{
						if (items[i].flags & EVERYTHING_IPC_FOLDER)
						{
							// add this folder ?
//							_viv_playlist_add_path(full_path_and_filename);
						}
						else
						{
							DWORD filename_len;
							char *p;

							// EVERYTHING_IPC_QUERY2_REQUEST_FULL_PATH_AND_NAME
							p = ((char *)cds->lpData) + items[i].data_offset;
							
							filename_len = *(DWORD *)p;
							if (filename_len < MAX_PATH)
							{
								WIN32_FIND_DATA fd;

								p += sizeof(DWORD);
								
								os_zero_memory(&fd,sizeof(WIN32_FIND_DATA));
								
								os_copy_memory(fd.cFileName,(wchar_t *)p,filename_len * sizeof(wchar_t));
								fd.cFileName[filename_len] = 0;
								
								if (_viv_is_valid_filename(&fd))
								{
									p += (filename_len + 1) * sizeof(wchar_t);
									
									// EVERYTHING_IPC_QUERY2_REQUEST_SIZE	
									if (_viv_everything_request_flags & EVERYTHING_IPC_QUERY2_REQUEST_SIZE)
									{
										fd.nFileSizeLow = *(DWORD *)p;
										p += sizeof(DWORD);
										fd.nFileSizeHigh = *(DWORD *)p;
										p += sizeof(DWORD);
									}

									// EVERYTHING_IPC_QUERY2_REQUEST_DATE_CREATED
									if (_viv_everything_request_flags & EVERYTHING_IPC_QUERY2_REQUEST_DATE_CREATED)
									{
										fd.ftCreationTime.dwLowDateTime = *(DWORD *)p;
										p += sizeof(DWORD);
										fd.ftCreationTime.dwHighDateTime = *(DWORD *)p;
										p += sizeof(DWORD);
									}
									
									// EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED
									if (_viv_everything_request_flags & EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED)
									{
										fd.ftLastWriteTime.dwLowDateTime = *(DWORD *)p;
										p += sizeof(DWORD);
										fd.ftLastWriteTime.dwHighDateTime = *(DWORD *)p;
										p += sizeof(DWORD);
									}
									
									_viv_playlist_add(&fd);
								}
							}
						}
					}

					if (cds->dwData == _VIV_COPYDATA_OPEN_EVERYTHING_SEARCH)
					{
						_viv_home(0,0);
					}
					
					break;
				}
			}
			
			break;
		}
		
		case WM_CLOSE:
			_viv_exit();
			return 0;
		
		case WM_SYSCOMMAND:
            if ((wParam&0xfff0)==SC_MINIMIZE && !config_multiple_instances)
            {
                // Launching fyto or opening another image restores this window via WM_COPYDATA.
                ShowWindow(hwnd,SW_HIDE);
                return 0;
            }
			
			switch(wParam)
			{
				case SC_MONITORPOWER:
				case SC_SCREENSAVE:

					// prevent sleep / monitor power off.

					if (config_prevent_sleep)
					{
						if (_viv_is_slideshow)
						{
							return 0;
						}
						
						if (_viv_is_animation_timer)
						{
							if (_viv_animation_play)
							{
								return 0;
							}
						}
					}
					
					break;
			}
			break;
		
        case WM_ENTERSIZEMOVE:
            _viv_in_sizemove=1;
            GetWindowRect(hwnd,&_viv_move_start_rect);
            break;
        case WM_SIZING:
            _viv_user_sized_window=1;
            _viv_manual_long_edge=0;
            break;
        case WM_EXITSIZEMOVE:
            _viv_in_sizemove=0;
            if(!_viv_is_fullscreen && !IsZoomed(hwnd) && !_viv_window_arranged(hwnd)) {
                RECT r; GetWindowRect(hwnd,&r);
                if(r.right-r.left!=_viv_move_start_rect.right-_viv_move_start_rect.left ||
                   r.bottom-r.top!=_viv_move_start_rect.bottom-_viv_move_start_rect.top) {
                    _viv_user_sized_window=1;
                    _viv_fit_box_wide=r.right-r.left; _viv_fit_box_high=r.bottom-r.top;
                }
                if(_viv_user_sized_window && !_viv_manual_long_edge)
                    _viv_remember_manual_size();
                _viv_fit_last_rect=r; _viv_fit_last_valid=1;
            }
            _viv_fit_image_window();
            break;

		case WM_SIZE:
		
			_viv_on_size();
            if(wParam==SIZE_RESTORED && !_viv_is_fullscreen && !_viv_prevent_on_size && !_viv_in_sizemove && !_viv_fitting_window && !_viv_changing_frame)
                PostMessage(hwnd,FYTO_REFIT_WINDOW,0,0);

			break;
			 
		case WM_MOVE:
		{
			if (!IsIconic(hwnd))
			{
				if (!IsMaximized(hwnd))
				{
					if (!_viv_is_fullscreen)
					{
						RECT rect;
						
						GetWindowRect(hwnd,&rect);
			
						if (!_viv_fitting_window) {
                            config_x = rect.left;
                            config_y = rect.top;
                        }
					}
				}
			}
			
            if(!_viv_is_fullscreen && !_viv_prevent_on_size && !_viv_in_sizemove && !_viv_fitting_window && !_viv_changing_frame){
                MONITORINFO mi;HMONITOR monitor=MonitorFromWindow(hwnd,MONITOR_DEFAULTTONEAREST);mi.cbSize=sizeof(mi);
                if(GetMonitorInfo(monitor,&mi) && (monitor!=_viv_fit_monitor || !EqualRect(&mi.rcWork,&_viv_fit_monitor_work)))
                    PostMessage(hwnd,FYTO_REFIT_WINDOW,0,0);
            }
			break;
		}
			
		case WM_NOTIFY:

			switch(((NMHDR *)lParam)->idFrom)
			{
				case VIV_ID_STATUS:
				
					if (_viv_status_hwnd)
					{

						switch(((NMHDR *)lParam)->code)
						{
							case NM_CLICK:
							{
								int item;
								
								item = ((NMMOUSE *)lParam)->dwItemSpec;

								// if we hit nothing use the last part.
								if (item < 0) 
								{
									item = (int)SendMessage(_viv_status_hwnd,SB_GETPARTS,0,0) - 1;
								}
								
								switch(item)
								{
									case 1:
										config_frame_minus = !config_frame_minus;
										_viv_status_update();
										break;
									
									default:
										break;
								}
															
								break;
							}
						}
					}
	
					break;
			}
			
			break;
			
		case WM_COMMAND:
		{
			_viv_command(LOWORD(wParam));
		
			break;
		}
		
		case WM_PASTE:
		
		debug_printf("paste\n");
		
			if (OpenClipboard(hwnd))
			{
				HGLOBAL hglobal;
				
				// try a hdrop
				hglobal = GetClipboardData(CF_HDROP);
				
				if (hglobal)
				{
					HDROP hdrop;
					
					hdrop = (HDROP)GlobalLock(hglobal);
					if (hdrop)
					{
						SendMessage(hwnd,WM_DROPFILES,(WPARAM)hdrop,0);

						GlobalUnlock(hglobal);
					}
				}

				CloseClipboard();
			}

			break;
		
		case WM_PAINT:
		{
			RECT rect;
			int wide;
			int high;
			PAINTSTRUCT ps;

            if (_viv_changing_frame)return 0;

			// paint the image.
			//
			// we get a list of RECTs that describe the update region.
			// we only want to render inside these RECTs as they are likely to be small (scrolling)
			// avoid stretching the entire image on each paint.
			// 
			// for shrink-stretching we set a HDC user clipping rect.
			// StretchBlt appears to honor this clipping RECT, the whole image is not stretched and is much faster.
			//
			// for magnify-stretching we use our own stretch function that avoids 
			// stretching the entire image.
			// StretchBlt DOES NOT honor the clipping RECT when magnifying.
			
			_viv_viewport_rect(&rect);
			wide = rect.right - rect.left;
			high = rect.bottom - rect.top;

			if (BeginPaint(hwnd,&ps))
			{
				HRGN update_hrgn;
                HDC target = ps.hdc;
                RECT damage;
                int saved_buffer = 0;

				update_hrgn = os_CreateRectRgn(0,0,0,0);

				// get visible region
				// this MUST be done between begin and end paint.
				GetRandomRgn(ps.hdc,update_hrgn,SYSRGN);
				
				if (os_is_nt)
				{
					POINT pt;

					GetDCOrgEx(ps.hdc,&pt);
					OffsetRgn(update_hrgn,-pt.x,-pt.y);
				}
				
				// mirror
				if ((os_GetLayout) && (os_GetLayout(ps.hdc) & LAYOUT_RTL))
				{
					HRGN mirror_hrgn;
					RECT rect;
					
					GetClientRect(hwnd,&rect);
					
					mirror_hrgn = os_mirror_region(update_hrgn,rect.right - rect.left);
					
					DeleteObject(update_hrgn);
					
					update_hrgn = mirror_hrgn;
				}

                if (!_viv_is_animation_paint && update_hrgn &&
                    IntersectRect(&damage, &ps.rcPaint, &rect))
                {
                    HDC buffer = fyto_paint_buffer_dc(&_viv_client_buffer, target, wide, rect.bottom);
                    HRGN damaged = buffer ? CreateRectRgnIndirect(&damage) : NULL;
                    if (damaged)
                    {
                        int clipped = CombineRgn(damaged, damaged, update_hrgn, RGN_AND);
                        if (clipped != ERROR && clipped != NULLREGION && (saved_buffer = SaveDC(buffer)))
                        {
                            if (SelectClipRgn(buffer, damaged) != ERROR)
                            {
                                CombineRgn(update_hrgn, damaged, damaged, RGN_COPY);
                                ps.hdc = buffer;
                            }
                            else RestoreDC(buffer, saved_buffer);
                        }
                        DeleteObject(damaged);
                    }
                }

//debug_printf("WM_PAINT\n")			;
				if ((wide) && (high))
				{
					int rx;
					int ry;
					int rw;
					int rh;

					rx = 0;
					ry = 0;
					rw = 0;
					rh = 0;

					// controls.
					/*
					if (_viv_get_controls_high())
					{
						rect.left = 0;
						rect.top = high;
						rect.right = wide;
						rect.bottom = rect.top + _viv_get_controls_high();
						
						FillRect(ps.hdc,&rect,(HBRUSH)(COLOR_WINDOW+1));
						ExcludeClipRect(ps.hdc,rect.left,rect.top,rect.right,rect.bottom);
					}
				*/
					if (_viv_preview.hbitmap || _viv_frame_count)
					{
						HDC mem_hdc;
						
						_viv_get_render_size(&rw,&rh);

						rw = (int)(rw * _viv_dst_zoom_values[_viv_dst_zoom_x_pos]);
						rh = (int)(rh * _viv_dst_zoom_values[_viv_dst_zoom_y_pos]);
						
			#if 0
						if (_viv_zoom_pos == 1)
						{
							if ((rw < _viv_image_wide) || (rw < _viv_image_wide))
							{
								rw = _viv_image_wide;
								rh = _viv_image_high;
							}
						}
			#endif
						
						rx = (((_viv_dst_pos_x - 250) * (wide*2)) / 1000) - (rw / 2) - _viv_view_x;
						ry = (((_viv_dst_pos_y - 250) * (high*2)) / 1000) - (rh / 2) - _viv_view_y;
						
			//			rh += (-dst_left_offset + dst_right_offset) * wide / 1000;
			//			rh += (-dst_top_offset + dst_bottom_offset) * high / 1000;

						mem_hdc = CreateCompatibleDC(ps.hdc);
						if (mem_hdc)
						{
							HBITMAP mip_hbitmap;
							int mip_wide;
							int mip_high;
							
debug_printf("PAINT %d %d %d\n",_viv_frame_position,rw,rh);
							if (_viv_preview.hbitmap &&
								(_viv_preview_matches_fit(&_viv_preview) ||
								 !_viv_frames || !_viv_frames[_viv_frame_position].hbitmap))
							{
                                mip_hbitmap = _viv_preview.hbitmap;
                                mip_wide = _viv_preview.wide;
                                mip_high = _viv_preview.high;
                            }
                            else
                                mip_hbitmap = _viv_get_mipmap(_viv_frames[_viv_frame_position].hbitmap,_viv_image_wide,_viv_image_high,rw,rh,&mip_wide,&mip_high,&_viv_frames[_viv_frame_position].mipmap, _viv_frames[_viv_frame_position].top_down);
							
							if (mip_hbitmap)
							{
								HGDIOBJ last_hbitmap;
								
								last_hbitmap = SelectObject(mem_hdc,mip_hbitmap);
								
								if (last_hbitmap)
								{
									if ((rw == mip_wide) && (rh == mip_high))
									{
										/* The display-size preview is already the final
										   bitmap for this paint: blit it directly instead
										   of first copying it into a render slot. */
										if (mip_hbitmap == _viv_preview.hbitmap)
										{
											BitBlt(ps.hdc,rx,ry,rw,rh,mem_hdc,0,0,SRCCOPY);
										}
										else if (!_viv_render_paint(ps.hdc, mem_hdc, mip_wide, mip_high, rx, ry, rw, rh, TRUE))
										{
										if (BitBlt(ps.hdc,rx,ry,rw,rh,mem_hdc,0,0,SRCCOPY))
										{
										}
										else
										{
											debug_printf("BitBlt failed %d\n",GetLastError());
										}
										}
									}
									else
									{
										int last_stretch_mode;
										int did_set_stretch_blt_mode;
										int is_halftone;
										int is_mag;

										did_set_stretch_blt_mode = 0;
										is_halftone = 0;
										is_mag = 0;
										
										if ((rw >= mip_wide) && (rh >= mip_high))
										{
											is_mag = 1;
										}
										
										if ((rw < mip_wide) || (rh < mip_high))
										{
											if (config_shrink_blit_mode == CONFIG_SHRINK_BLIT_MODE_HALFTONE)
											{
												is_halftone = 1;
												last_stretch_mode = SetStretchBltMode(ps.hdc,HALFTONE);
												SetBrushOrgEx(ps.hdc,-rx,-ry,NULL);
											}
											else
											{
												last_stretch_mode = SetStretchBltMode(ps.hdc,COLORONCOLOR);
											}

											did_set_stretch_blt_mode = 1;
										}
										else
										if ((rw > mip_wide) || (rh > mip_high))
										{
											if (config_mag_filter == CONFIG_MAG_FILTER_HALFTONE)
											{
												is_halftone = 1;
												last_stretch_mode = SetStretchBltMode(ps.hdc,HALFTONE);
											}
											else
											{
												last_stretch_mode = SetStretchBltMode(ps.hdc,COLORONCOLOR);
											}
											
											did_set_stretch_blt_mode = 1;
										}									
								
										{
											DWORD region_size;
									
											region_size = GetRegionData(update_hrgn,0,NULL);
											if (region_size)
											{
												small_pool_t region_data_small_pool;
												RGNDATA *region_data;

												small_pool_init(&region_data_small_pool);
												
												region_data = small_pool_alloc(&region_data_small_pool,region_size);
												
												if (GetRegionData(update_hrgn,region_size,region_data))
												{
													RECT *rect_p;
													DWORD rect_run;

													
													// StretchBlt is REALLY SLOW when there is a complex clipping region.
													// only call StretchBlt for a simple rect clipping region.
													//
													// this only works for halftone
													// don't bother breaking down into simple rects if we are magnifying.

													rect_p = (RECT *)region_data->Buffer;
													rect_run = region_data->rdh.nCount;
													
													while(rect_run)
													{
														if (is_halftone)
														{
															HRGN clip_hrgn;
														
															clip_hrgn = CreateRectRgn(rect_p->left,rect_p->top,rect_p->right,rect_p->bottom);
															if (clip_hrgn)
															{
																if (SelectClipRgn(ps.hdc,clip_hrgn) != ERROR)
																{
																	if (!_viv_render_paint(ps.hdc, mem_hdc, mip_wide, mip_high, rx, ry, rw, rh, rect_run == 1))
																	{
																	if (StretchBlt(ps.hdc,rx,ry,rw,rh,mem_hdc,0,0,mip_wide,mip_high,SRCCOPY))
																	{
																	}
																	else
																	{
																		debug_printf("StretchBlt failed %d\n",GetLastError());
																	}
																	}
																}
																
																DeleteObject(clip_hrgn);
															}
														}
														else
														{
															if (is_mag)
															{
																int paint_left;
																int paint_right;
																int paint_wide;
																int paint_top;
																int paint_bottom;
																int paint_high;
																
																paint_left = rx;
																paint_right = rx + rw;
																paint_top = ry;
																paint_bottom = ry + rh;
																
																if (paint_left < 0)
																{
																	paint_left = 0;
																}
																
																if (paint_right > wide)
																{
																	paint_right = wide;
																}
																
																if (paint_top < 0)
																{
																	paint_top = 0;
																}
																
																if (paint_bottom > high)
																{
																	paint_bottom = high;
																}
																
																paint_wide = paint_right - paint_left;
																paint_high = paint_bottom - paint_top;
																
																// are we drawing the whole thing?
																if ((rect_p->right - rect_p->left >= paint_wide) && (rect_p->bottom - rect_p->top >= paint_high))
																{
																	// if the clipping region is the full area, just use stretchblt, which is faster.
																	if (_viv_StretchBltStitch(ps.hdc,rx,ry,rw,rh,mem_hdc,0,0,mip_wide,mip_high,SRCCOPY,rect_p->left,rect_p->top,rect_p->right - rect_p->left,rect_p->bottom - rect_p->top))
																	{
																	}
																	else
																	{
																		debug_printf("StretchBlt failed %d\n",GetLastError());
																	}
																}
																else
																{
																	// use our own stretch that only renders the clipping rect region.
																	// where as StretchBlt ignores the clipping region and renders the entire dst region.
																	_viv_stretch_blt(ps.hdc,rx,ry,rw,rh,mem_hdc,mip_wide,mip_high,rect_p->left,rect_p->top,rect_p->right - rect_p->left,rect_p->bottom - rect_p->top);
																}
															}
															else
															{
																if (StretchBlt(ps.hdc,rx,ry,rw,rh,mem_hdc,0,0,mip_wide,mip_high,SRCCOPY))
																{
																}
																else
																{
																	debug_printf("StretchBlt failed %d\n",GetLastError());
																}
															}
														}
															
														rect_p++;
														rect_run--;
													}

													if (is_halftone)
													{
														SelectClipRgn(ps.hdc,NULL);
													}
												}

												small_pool_kill(&region_data_small_pool);
											}
										}

										if (did_set_stretch_blt_mode)
										{
											SetStretchBltMode(ps.hdc,last_stretch_mode);
										}
									}

									SelectObject(mem_hdc,last_hbitmap);								
								}
								else
								{
									debug_printf("SelectObject failed %d\n",GetLastError());
								}
									
								//ExcludeClipRect(ps.hdc,rx,ry,rx+rw,ry+rh);
							}
							
							DeleteDC(mem_hdc);
						}
						else
						{
							debug_printf("CreateCompatibleDC failed %d\n",GetLastError());
						}
					}

					{
						HBRUSH hbrush;
						
						hbrush = CreateSolidBrush(_viv_is_fullscreen ? RGB(config_fullscreen_background_color_r,config_fullscreen_background_color_g,config_fullscreen_background_color_b) : RGB(config_windowed_background_color_r,config_windowed_background_color_g,config_windowed_background_color_b));
						
						if (hbrush)
						{
							os_fill_clipped_rect(ps.hdc,rect.left,rect.top,rect.right - rect.left,rect.bottom - rect.top,rx,ry,rw,rh,hbrush);
						
							DeleteObject(hbrush);
						}
					}
				}
				
                if (!_viv_frame_count && !_viv_preview.hbitmap) _viv_paint_empty(ps.hdc);
                else fyto_paint_image_hover(ps.hdc);
				_viv_is_animation_paint = 0;
				
				DeleteObject(update_hrgn);
				
                if (ps.hdc != target)
                {
                    RestoreDC(ps.hdc, saved_buffer);
                    BitBlt(target,damage.left,damage.top,damage.right-damage.left,damage.bottom-damage.top,
                        ps.hdc,damage.left,damage.top,SRCCOPY);
                    ps.hdc = target;
                }
				EndPaint(hwnd,&ps);
			}
			else
			{
				debug_printf("BeginPaint failed %d\n",GetLastError());
			}
			
			return 0;
		}
			
		case WM_ERASEBKGND:
			return 1;
			
        case WM_GETMINMAXINFO:
            if(!config_show_caption && !config_show_thickframe && !_viv_is_fullscreen) {
                MINMAXINFO *m=(MINMAXINFO *)lParam;
                DefWindowProc(hwnd,msg,wParam,lParam);
                m->ptMinTrackSize.x=64; m->ptMinTrackSize.y=64;
                return 0;
            }

			{
				int wide;
				int high;
				RECT rect;
				BOOL is_menu;
				
				wide = _viv_toolbar_get_wide();
				high = _viv_get_status_high() + _viv_get_controls_high();
				
				is_menu = GetMenu(_viv_hwnd) ? TRUE : FALSE;
			
				rect.left = 0;
				rect.top = 0;
				rect.right = wide;
				rect.bottom = high;
				
				AdjustWindowRectEx(&rect,os_get_window_style(hwnd),is_menu,os_get_window_ex_style(hwnd));

				((MINMAXINFO *)lParam)->ptMinTrackSize.x = rect.right - rect.left; 
				((MINMAXINFO *)lParam)->ptMinTrackSize.y = rect.bottom - rect.top;
			}

			break;
	}
	
	return DefWindowProc(hwnd,msg,wParam,lParam);
}
#include "audit_trace.h"
static LRESULT CALLBACK _viv_proc(HWND hwnd,UINT msg,WPARAM wp,LPARAM lp)
{
    LARGE_INTEGER start,end;LRESULT result;
    BOOL trace=fyto_audit_enabled() && (msg==WM_PAINT || msg==WM_MOUSEWHEEL || msg==WM_KEYDOWN || msg==WM_TIMER || msg==_VIV_WM_REPLY);
    if(trace)QueryPerformanceCounter(&start);
    result=_viv_proc_inner(hwnd,msg,wp,lp);
    if(trace){
        QueryPerformanceCounter(&end);
        fyto_audit_record(msg,start,end,_viv_requested_fd.cFileName,_viv_frame_fd?_viv_frame_fd->cFileName:L"");
    }
    return result;
}


static int _viv_process_install_command_line_options(wchar_t *cl)
{
	wchar_t *p;
	wchar_t buf[STRING_SIZE];
	DWORD install_flags;
	DWORD uninstall_flags;
	int appdata;
	int is_runas;
	wchar_t install_path[STRING_SIZE];
	wchar_t install_options[STRING_SIZE];
	wchar_t uninstall_path[STRING_SIZE];
	int startmenu;
	wchar_t *cl_start;
	int is_admin_install;
	int is_standard_user_install;
	
	startmenu = 0;
	install_flags = 0;
	uninstall_flags = 0;
	appdata = 0;
	is_runas = 0;
	is_admin_install = 0;
	is_standard_user_install = 0;
	install_path[0] = 0;
	install_options[0] = 0;
	uninstall_path[0] = 0;

	p = string_skip_ws(cl);
	
	// skip exe filename
	p = string_get_word(p,buf);
	p = string_skip_ws(p);

	cl_start = p;

	// skip first parameter.
	for(;;)
	{
		wchar_t *bufstart;
		BOOL was_quote;
		
		// no more text?
		if (!*p)
		{
			break;
		}
		
		was_quote = FALSE;
		if (*p == '"')
		{
			was_quote = TRUE;
		}
		
		p = string_get_word(p,buf);
		p = string_skip_ws(p);
		
		bufstart = buf;
		
		// treat switches with a '.' as a filename.
		// eg: voidimageviewer.exe -my-image.png
		if ((!was_quote) && ((*bufstart == '/') || (*bufstart == '-')) && (!string_is_dot(buf)))
		{
			bufstart++;
			
			if (string_icompare_lowercase_ascii(bufstart,"install") == 0)
			{
				p = string_get_word(p,install_path);
				p = string_skip_ws(p);				

				uninstall_path[0] = 0;

				is_admin_install = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"install-options") == 0)
			{
				p = string_get_word(p,install_options);
				p = string_skip_ws(p);				

				is_admin_install = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"uninstall") == 0)
			{
				p = string_get_word(p,uninstall_path);
				p = string_skip_ws(p);			
				
				// no uninstall path?
				if (!uninstall_path[0])	
				{
					// caller will need to manually delete voidimageviewer.exe
					string_get_exe_path(uninstall_path);
				}

				// uninstall all
				uninstall_flags = 0xffffffff;
				install_flags = 0;
				startmenu = -1;

				install_path[0] = 0;
				
				is_admin_install = 1;
				is_standard_user_install = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"appdata") == 0)
			{
				appdata = 1;
				is_admin_install = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"noappdata") == 0)
			{
				appdata = -1;
				is_admin_install = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"startmenu") == 0)
			{
				startmenu = 1;
				is_admin_install = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"nostartmenu") == 0)
			{
				startmenu = -1;
				is_admin_install = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"isrunas") == 0)
			{
				is_runas = 1;
			}
			else
			{
				int exti;
				int is_no;
				
				is_no = 0;
			
				if (string_istartwith_lowercase_ascii(bufstart,"no"))
				{
					bufstart += 2;
					is_no = 1;
				}
				
				for(exti=0;exti<_VIV_ASSOCIATION_COUNT;exti++)
				{
					if (string_icompare_lowercase_ascii(bufstart,_viv_association_extensions[exti]) == 0)
					{
						if (is_no)
						{
							uninstall_flags |= 1 << exti;
						}
						else
						{
							install_flags |= 1 << exti;
						}
						
						is_standard_user_install = 1;
						break;
					}
				}
			}
		}
	}
	
	// debug_printf("isrunas %d install_flags %u uninstall_flags %u\n",is_runas,install_flags,uninstall_flags);

	// do associationas as standard user
	if (!is_runas)
	{
		if (install_flags)
		{
			_viv_install_association(install_flags);
		}
	
		if (uninstall_flags)
		{
			_viv_uninstall_association(uninstall_flags);
		}
	}
		
	if (is_admin_install)
	{
		if (!os_is_admin())
		{
			if (!is_runas)
			{
				wchar_t exe_filename[STRING_SIZE];
				wchar_t params[STRING_SIZE];
				wchar_t cwd[STRING_SIZE];
				
				_viv_get_exe_filename(exe_filename);
				GetCurrentDirectory(STRING_SIZE,cwd);
				
				string_copy_utf8(params,(const utf8_t *)"/isrunas ");
				string_cat(params,cl_start);
				
				os_shell_execute(0,exe_filename,1,"runas",params);
				
				return 1;
			}
		}
	}
	
	if (appdata > 0)
	{	
		config_appdata = 1;
		
		config_save_settings(config_appdata);

		// appdata enabled.
		config_save_settings(0);
	}
	else
	if (appdata < 0)
	{
		config_appdata = 0;
		
		// appdata disabled
		config_save_settings(0);
	}
	
	if (startmenu > 0)
	{
		_viv_install_start_menu_shortcuts();
	}
	else
	if (startmenu < 0)
	{
		_viv_uninstall_start_menu_shortcuts();
	}
	
	if (install_path[0])
	{
		wchar_t temp_path[STRING_SIZE];
		
		// make sure no other process is running.
		_viv_close_existing_process();
		
		string_get_exe_path(temp_path);
		
		os_make_sure_path_exists(install_path);
		
		_viv_install_copy_file(install_path,temp_path,(const utf8_t *)"fyto.exe",1);
		_viv_install_copy_file(install_path,temp_path,(const utf8_t *)"Uninstall.exe",0);
		_viv_install_copy_file(install_path,temp_path,(const utf8_t *)"Changes.txt",0);
		
		if (install_options[0])
		{
			wchar_t new_exe_filename_wbuf[STRING_SIZE];
			
			string_path_combine_utf8(new_exe_filename_wbuf,install_path,(const utf8_t *)"fyto.exe");
			
			os_shell_execute(0,new_exe_filename_wbuf,1,NULL,install_options);
		}
	}
	
	if (uninstall_path[0])
	{
		wchar_t path[STRING_SIZE];
		
		// make sure no other process is running.
		_viv_close_existing_process();
		
		// remove %APPDATA%\voidimageviewer
		if (string_get_appdata_voidimageviewer_path(path))
		{
			_viv_uninstall_delete_file(path,(const utf8_t *)"fyto.ini");

			RemoveDirectory(path);
		}
					
		_viv_uninstall_delete_file(uninstall_path,(const utf8_t *)"Uninstall.exe");
		_viv_uninstall_delete_file(uninstall_path,(const utf8_t *)"Changes.txt");
		_viv_uninstall_delete_file(uninstall_path,(const utf8_t *)"fyto.ini");
		_viv_uninstall_delete_file(uninstall_path,(const utf8_t *)"fyto.exe");
		
		RemoveDirectory(uninstall_path);
	}
	
	if ((is_admin_install) || (is_standard_user_install))
	{
		return 1;
	}
	
	return 0;
}

static void _viv_apply_launch_geometry(int start_fullscreen,int start_window,int start_maximized,
    int set_window_rect,int window_x,int window_y,int window_wide,int window_high)
{
	if (start_fullscreen)
	{
		if (!_viv_is_fullscreen)
		{
			_viv_toggle_fullscreen();
			
			if (start_maximized)
			{
				_viv_fullscreen_is_maxed = 1;
			}
		}
	}
	else
	{
		if (start_window)
		{
            if(IsZoomed(_viv_hwnd))ShowWindow(_viv_hwnd,SW_RESTORE);
			if (_viv_is_fullscreen)
			{
				_viv_toggle_fullscreen();
			}
		}
		else
		{
			if (set_window_rect)
			{
				SetWindowPos(_viv_hwnd,0,window_x,window_y,window_wide,window_high,SWP_NOZORDER|SWP_NOACTIVATE);
			}
		}

		if (start_maximized)
		{
			if (!_viv_is_window_maximized(_viv_hwnd))
			{
				ShowWindow(_viv_hwnd,SW_MAXIMIZE);
			}
		}
	}
}

static void _viv_process_command_line(wchar_t *cl)
{
	int setup_window=0;
	wchar_t *p;
	wchar_t buf[STRING_SIZE];
	wchar_t single[STRING_SIZE];
	int file_count;
	int start_slideshow;
	int start_fullscreen;
	int start_window;
	int window_x;
	int window_y;
	int window_wide;
	int window_high;
	int set_window_rect;
	RECT rect;
	int start_maximized;
	
	debug_printf("cl: %S\n",cl);
	
	start_slideshow = 0;
	start_fullscreen = 0;
	start_window = 0;
	start_maximized = 0;
	p = cl;
	file_count = 0;
	single[0] = 0;
	set_window_rect = 0;
	GetWindowRect(_viv_hwnd,&rect);

	window_x = rect.left;
	window_y = rect.top;
	window_wide = rect.right - rect.left;
	window_high = rect.bottom - rect.top;
	
	p = string_skip_ws(p);
	
	// skip exe filename
	p = string_get_word(p,buf);
	p = string_skip_ws(p);

	// skip first parameter.
	for(;;)
	{
		wchar_t *bufstart;
		BOOL was_quote;

		// no more text?
		if (!*p)
		{
			break;
		}
		
		was_quote = FALSE;
		if (*p == '"')
		{
			was_quote = TRUE;
		}

		p = string_get_word(p,buf);
		p = string_skip_ws(p);
		
		bufstart = buf;
		
		// treat switches with a '.' as a filename.
		if ((!was_quote) && ((*bufstart == '/') || (*bufstart == '-')) && (!string_is_dot(buf)))
		{
			bufstart++;
			
            if (string_icompare_lowercase_ascii(bufstart,"setup") == 0)
            {
                // The installer launches "/setup" once after installing; show the
                // default-format dialog a single time from here.
                setup_window=1;
                fyto_formats_requested=1;
                fyto_formats_auto=1;
            }
            else
            if (string_icompare_lowercase_ascii(bufstart,"formats") == 0)
            {
                fyto_formats_requested=1;
                if(fyto_startup_complete)PostMessageW(_viv_hwnd,WM_COMMAND,60003,0);
            }
            else
			if (string_icompare_lowercase_ascii(bufstart,"slideshow") == 0)
			{
				start_slideshow = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"fullscreen") == 0)
			{
				start_fullscreen = 1;	
				start_window = 0;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"window") == 0)
			{
				start_fullscreen = 0;	
				start_window = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"maximized") == 0)
			{
				start_fullscreen = 0;	
				start_window = 1;
				start_maximized = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"ontop") == 0)
			{
				_viv_command(VIV_ID_VIEW_ONTOP_ALWAYS);
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"shuffle") == 0)
			{
				config_shuffle = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"everything") == 0)
			{
				p = string_get_word(p,buf);
				p = string_skip_ws(p);
				
				_viv_send_everything_search(0,0,0,buf);
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"random") == 0)
			{
				p = string_get_word(p,buf);
				p = string_skip_ws(p);
				
				_viv_send_everything_search(0,0,1,buf);
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"minimal") == 0)
			{
				_viv_command(VIV_ID_VIEW_PRESET_1);
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"x") == 0)
			{
				p = string_get_word(p,buf);
				p = string_skip_ws(p);
				
				window_x = string_to_int(buf);
				set_window_rect = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"y") == 0)
			{
				p = string_get_word(p,buf);
				p = string_skip_ws(p);
				
				window_y = string_to_int(buf);
				set_window_rect = 1;
			}		
			else
			if (string_icompare_lowercase_ascii(bufstart,"width") == 0)
			{
				p = string_get_word(p,buf);
				p = string_skip_ws(p);
				
				window_wide = string_to_int(buf);
				set_window_rect = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"height") == 0)
			{
				p = string_get_word(p,buf);
				p = string_skip_ws(p);
				
				window_high = string_to_int(buf);
				set_window_rect = 1;
			}		
			else
			if (string_icompare_lowercase_ascii(bufstart,"rate") == 0)
			{
				p = string_get_word(p,buf);
				p = string_skip_ws(p);

				config_slideshow_rate = string_to_int(buf);
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"name") == 0)
			{
				config_nav_sort = CONFIG_NAV_SORT_NAME;
				config_nav_sort_ascending = 1;
			}
			else			
			if (string_icompare_lowercase_ascii(bufstart,"dm") == 0)
			{
				config_nav_sort = CONFIG_NAV_SORT_DATE_MODIFIED;
				config_nav_sort_ascending = 0;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"dc") == 0)
			{
				config_nav_sort = CONFIG_NAV_SORT_DATE_CREATED;
				config_nav_sort_ascending = 0;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"path") == 0)
			{
				config_nav_sort = CONFIG_NAV_SORT_FULL_PATH_AND_FILENAME;
				config_nav_sort_ascending = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"size") == 0)
			{
				config_nav_sort = CONFIG_NAV_SORT_SIZE;
				config_nav_sort_ascending = 0;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"ascending") == 0)
			{
				config_nav_sort_ascending = 1;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"descending") == 0)
			{
				config_nav_sort_ascending = 0;
			}
			else
			if (string_icompare_lowercase_ascii(bufstart,"isrunas") == 0)
			{
				// ignore this for non-install commands.
			}
			else
			{
				_viv_command_line_options();
			}
		}
		else
		{
			if (*buf && !fyto_formats_window && !fyto_is_setup_sample(buf))
			{
				if (file_count == 0)
				{
					// new playlist
					if (_viv_random)
					{
						mem_free(_viv_random);
						
						_viv_random = 0;
					}
					
					_viv_playlist_clearall();
				}
				
				if (file_count == 1)
				{
					// add the last single
					_viv_playlist_add_filename(single);
				}

				if (file_count >= 1)
				{
					// add this file
					_viv_playlist_add_filename(buf);
				}
			
				if (file_count == 0)
				{
					string_copy(single,buf);
				}
				
				file_count++;
			}
		}
	}
	
	debug_printf("file count %d\n",file_count);

	if (file_count >= 1)
	{
		const wchar_t *open_filename;
	
		if (_viv_random)
		{
			mem_free(_viv_random);
			
			_viv_random = 0;
		}
		
		open_filename = NULL;
		
		if (file_count > 1)
		{
			// treat as a playlist.
			if (_viv_playlist_start)
			{
				open_filename = _viv_playlist_start->fd.cFileName;
			}
		}
		else
		if (file_count == 1)
		{
			open_filename = single;
		}
		
		// open the first image found (if multiple images passed).
		// if we only specified a single image, use the single image filename.
        if(open_filename && !set_window_rect)fyto_open_image_on_primary(_viv_hwnd);
        /* Decode once for the final view, rather than for a transient startup
           rectangle which the fullscreen/maximized switch immediately replaces. */
        _viv_apply_launch_geometry(start_fullscreen || (start_slideshow && !start_window),
            start_window,start_maximized,set_window_rect,
            window_x,window_y,window_wide,window_high);
        if ((open_filename) && (_viv_open_from_filename(open_filename)))
		{
			// all good.
		}
		else
		{
			_viv_file_not_found = 1;
			_viv_status_update();
		}
	}
	
	if (start_slideshow)
	{
		_viv_slideshow();
	}
	
    _viv_apply_launch_geometry(start_fullscreen,start_window,start_maximized,
        set_window_rect,window_x,window_y,window_wide,window_high);
    if(setup_window && !file_count && !_viv_frame_count){
        RECT work,empty;
        if(_viv_is_fullscreen)_viv_toggle_fullscreen();
        if(IsZoomed(_viv_hwnd))ShowWindow(_viv_hwnd,SW_RESTORE);
        os_MonitorRectFromWindow(_viv_hwnd,0,&work);fyto_empty_window_rect(&empty,&work);
        SetWindowPos(_viv_hwnd,NULL,empty.left,empty.top,empty.right-empty.left,empty.bottom-empty.top,SWP_NOZORDER|SWP_NOACTIVATE);
    }

}

static int _viv_init(int nCmdShow)
{
	RECT rect;
	STARTUPINFO si;
	int show_maximized;
	DWORD window_style;
	
	os_init();
	show_maximized = 0;
	
	debug_printf("%u\n",sizeof(_viv_key_list_t));
	
	_viv_key_list = mem_alloc(sizeof(_viv_key_list_t));
	
	_viv_key_list_init(_viv_key_list);
	
	// setup keys.
	{
		int i;
		
		for(i=0;i<_VIV_DEFAULT_KEY_COUNT;i++)
		{
			viv_key_add(_viv_command_index_from_command_id(_viv_default_keys[i].command_id),_viv_default_keys[i].key_flags);
		}
	}
	
	// init _viv_dst_zoom_values
	
	_viv_dst_zoom_values = mem_alloc(sizeof(float) * _VIV_DST_ZOOM_MAX);
	
	{
		int i;
		float f;
		
		f = 1.0;
		
		i = _VIV_DST_ZOOM_ONE;
		while(i >= 0)
		{
			_viv_dst_zoom_values[i] = f;
			f /= 1.02;
			
			i--;
		}
		
		f = 1.0;
		
		i = _VIV_DST_ZOOM_ONE;
		while(i < _VIV_DST_ZOOM_MAX)
		{
			_viv_dst_zoom_values[i] = f;
			f *= 1.02;
			
			i++;
		}
	}
	
	debug_printf("viv %d.%d.%d.%d%s %s\n",VERSION_MAJOR,VERSION_MINOR,VERSION_REVISION,VERSION_BUILD,VERSION_TYPE,VERSION_TARGET_MACHINE);
	
	os_hinstance = GetModuleHandle(0);
	
	_viv_current_fd = (WIN32_FIND_DATA *)mem_alloc(sizeof(WIN32_FIND_DATA));
	os_zero_memory(_viv_current_fd,sizeof(WIN32_FIND_DATA));

	_viv_preload_fd = (WIN32_FIND_DATA *)mem_alloc(sizeof(WIN32_FIND_DATA));
	os_zero_memory(_viv_preload_fd,sizeof(WIN32_FIND_DATA));
	
	_viv_last_fd = (WIN32_FIND_DATA *)mem_alloc(sizeof(WIN32_FIND_DATA));
	os_zero_memory(_viv_last_fd,sizeof(WIN32_FIND_DATA));

	_viv_frame_fd = (WIN32_FIND_DATA *)mem_alloc(sizeof(WIN32_FIND_DATA));
	os_zero_memory(_viv_frame_fd,sizeof(WIN32_FIND_DATA));
	
	_viv_load_fd = (WIN32_FIND_DATA *)mem_alloc(sizeof(WIN32_FIND_DATA));
	os_zero_memory(_viv_load_fd,sizeof(WIN32_FIND_DATA));
	
	debug_printf("CoInitializeEx\n");
	CoInitializeEx(NULL, COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);
	
    // this resolves ATL window thunking problem when Microsoft Layer for Unicode (MSLU) is used
    DefWindowProc(NULL,0,0,0);
    
	// init common controls
	
	debug_printf("InitCommonControlsEx\n");
	{
		INITCOMMONCONTROLSEX icex;

		icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
		icex.dwICC = ICC_STANDARD_CLASSES | ICC_BAR_CLASSES | ICC_WIN95_CLASSES;
		InitCommonControlsEx(&icex);
	}

	InitializeCriticalSection(&_viv_cs);
	
	// Initialize GDI+.
	if (os_GdiplusStartup)
	{
		os_GdiplusStartupInput_t gdiplusStartupInput;
		int gdiplus_ret;
		
		gdiplusStartupInput.GdiplusVersion = 1;
		gdiplusStartupInput.DebugEventCallback = NULL;
		gdiplusStartupInput.SuppressBackgroundThread = FALSE;
		gdiplusStartupInput.SuppressExternalCodecs = FALSE;
	
		gdiplus_ret = os_GdiplusStartup(&os_GdiplusToken,&gdiplusStartupInput,NULL);
	}

	// load settings
	config_load_settings();
		_viv_apply_theme();
	
	// config_maximized will be overwritten when we show are normal window
	// so save it now and apply it later.
	show_maximized = config_maximized;
	
	// process install command line options
	{
		if (_viv_process_install_command_line_options(GetCommandLineW()))
		{
			_viv_kill();
			
			return 0;
		}
	}

	// mutex
	if (!config_multiple_instances)
	{
		SetLastError(0);

		_viv_mutex = CreateMutexA(NULL,0,"fyto");
		
		if (GetLastError() == ERROR_ALREADY_EXISTS)
		{
			HWND hwnd;
			
			hwnd = FindWindowA("fyto",0);
			
			if (hwnd)
			{
				COPYDATASTRUCT cds;
				wchar_t *command_line;
				wchar_t cwd[STRING_SIZE];
				int size;
				char *buf;
				char *d;

				// allow this process to set focus
				SetForegroundWindow(hwnd);
				
				command_line = GetCommandLineW();
				GetCurrentDirectory(STRING_SIZE,cwd);
				
				si.cb = sizeof(STARTUPINFO);
				GetStartupInfo(&si);
    if(fyto_setup_launch()){show_maximized=0;si.dwFlags|=STARTF_USESHOWWINDOW;si.wShowWindow=SW_SHOWNORMAL;}
				
				if (!(si.dwFlags & STARTF_USESHOWWINDOW))
				{
					si.wShowWindow = nCmdShow;
				}
				
				// calc size
				size = sizeof(DWORD) + (((int)string_length(command_line) + 1) * sizeof(wchar_t)) + (((int)string_length(cwd) + 1) * sizeof(wchar_t));
				buf = (char *)mem_alloc(size);
				
				// fill in
				d = buf;
				*(DWORD *)d = si.wShowWindow;
				d += sizeof(DWORD);
				string_copy((wchar_t *)d,command_line);
				d += ((string_length(command_line) + 1) * sizeof(wchar_t));
				string_copy((wchar_t *)d,cwd);
				d += ((string_length(cwd) + 1) * sizeof(wchar_t));

				// setup copydata struct
				cds.lpData = buf;
				cds.cbData = size;
				cds.dwData = _VIV_COPYDATA_COMMAND_LINE;

				SendMessage(hwnd,WM_COPYDATA,(WPARAM)0,(LPARAM)&cds);
				
				mem_free(buf);
			}
			
			_viv_kill();
			
			return 0;
		}
	}
	
	os_RegisterClassEx(
		CS_DBLCLKS | CS_VREDRAW | CS_HREDRAW,
		_viv_proc,
		(HICON)LoadImage(os_hinstance,MAKEINTRESOURCE(IDI_ICON1),IMAGE_ICON,GetSystemMetrics(SM_CXICON),GetSystemMetrics(SM_CXICON),0),
		LoadCursor(NULL,IDC_ARROW),
		(HBRUSH)(COLOR_BTNFACE+1),
		"fyto",
		(HICON)LoadImage(os_hinstance,MAKEINTRESOURCE(IDI_ICON1),IMAGE_ICON,GetSystemMetrics(SM_CXSMICON),GetSystemMetrics(SM_CYSMICON),0));
	
	_viv_hmenu = _viv_create_menu();
	/* The menu exists now; the earlier theme pass ran before it did. */
	_viv_apply_menu_theme();
	
	rect.left = config_x;
	rect.top = config_y;
	rect.right = config_x + config_wide;
	rect.bottom = config_y + config_high;
	
    // Start on primary even when Explorer and the cursor are on another screen.
    {RECT work;fyto_primary_work_rect(&work);fyto_empty_window_rect(&rect,&work);}

    _viv_fit_box_wide=rect.right-rect.left;
    _viv_fit_box_high=rect.bottom-rect.top;
	window_style = WS_CAPTION | WS_THICKFRAME | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX | WS_CLIPCHILDREN | WS_CLIPSIBLINGS;

	_viv_hwnd = os_CreateWindowEx(
		WS_EX_TOOLWINDOW,
		"fyto",
		"fyto",
		window_style,
		rect.left,rect.top,rect.right - rect.left,rect.bottom - rect.top,
		0,NULL,os_hinstance,NULL);
	
    SendMessageW(_viv_hwnd,WM_SETICON,ICON_BIG,(LPARAM)LoadImageW(os_hinstance,MAKEINTRESOURCEW(IDI_ICON1),IMAGE_ICON,32,32,LR_SHARED));
    SendMessageW(_viv_hwnd,WM_SETICON,ICON_SMALL,(LPARAM)LoadImageW(os_hinstance,MAKEINTRESOURCEW(IDI_ICON1),IMAGE_ICON,16,16,LR_SHARED));
	if ((!config_show_caption) || (!config_show_thickframe))
	{
		_viv_update_frame(NULL);
	}
		
	os_make_rect_completely_visible(_viv_hwnd,&rect);
		
	SetWindowPos(_viv_hwnd,0,rect.left,rect.top,rect.right - rect.left,rect.bottom - rect.top,SWP_NOZORDER|SWP_NOACTIVATE);

	// allow non-admin/admins to close this window.
	if (os_ChangeWindowMessageFilterEx)
	{
		// MSGFLT_ALLOW = 1
		os_ChangeWindowMessageFilterEx(_viv_hwnd,WM_CLOSE,1,0);
	}
		
	_viv_status_show(config_show_status);
	_viv_controls_show(config_show_controls);
	
	DragAcceptFiles(_viv_hwnd,TRUE);

	_viv_update_title();
	_viv_update_exif();

	_viv_update_ontop();
	
	si.cb = sizeof(STARTUPINFO);
	GetStartupInfo(&si);
    if(fyto_setup_launch()){show_maximized=0;si.dwFlags|=STARTF_USESHOWWINDOW;si.wShowWindow=SW_SHOWNORMAL;}

	if (!(si.dwFlags & STARTF_USESHOWWINDOW))
	{
		si.wShowWindow = nCmdShow;
	}
	
	// default is to shownormal.
	// if its anything else, like minimize/maximize to that before we apply the command line.
	if (si.wShowWindow != SW_SHOWNORMAL)
	{
		ShowWindow(_viv_hwnd,si.wShowWindow);
		UpdateWindow(_viv_hwnd);
	}
	
	if (show_maximized)
	{
		ShowWindow(_viv_hwnd,SW_MAXIMIZE);
	}
	
	_viv_process_command_line(GetCommandLineW());

	// if we didn't show the window above, make sure it 
	// is shown now.
	if (si.wShowWindow == SW_SHOWNORMAL)
	{
		ShowWindow(_viv_hwnd,SW_SHOW);
		UpdateWindow(_viv_hwnd);
	}

	return 1;
}

static void _viv_kill(void)
{
    fyto_hover_stop();
    fyto_hover_presentation_destroy();
	exif_shutdown();
    title_release_fonts();
    fyto_paint_buffer_release(&title_buffer);
    fyto_paint_buffer_release(&_viv_client_buffer);
	_viv_show_cursor();

	// don't load another image..
	if (_viv_load_image_next_fd)
	{
		mem_free(_viv_load_image_next_fd);
		
		_viv_load_image_next_fd = 0;
	}
	
    // Cancel pending reads before releasing resources shared with the workers.
    _viv_cancel_load(FALSE);
    if (_viv_retired_load) _viv_cancel_thread_io(_viv_retired_load->thread);
    if (_viv_directory_scan)
    {
        InterlockedExchange(&_viv_directory_scan->cancelled, 1);
        _viv_cancel_thread_io(_viv_directory_scan->thread);
    }

    if ((_viv_load_image_thread && WaitForSingleObject(_viv_load_image_thread, 250) != WAIT_OBJECT_0) ||
        (_viv_retired_load && WaitForSingleObject(_viv_retired_load->thread, 250) != WAIT_OBJECT_0) ||
        (_viv_directory_scan && WaitForSingleObject(_viv_directory_scan->thread, 250) != WAIT_OBJECT_0))
    {
        // The exit command has saved settings. A stalled driver must not keep the window open.
        TerminateProcess(GetCurrentProcess(), 0);
        return;
    }
    if (_viv_active_load)
    {
        _viv_release_load(_viv_active_load);
        _viv_active_load = NULL;
    }
    if (_viv_retired_load)
    {
        _viv_release_load(_viv_retired_load);
        _viv_retired_load = NULL;
    }
    _viv_free_directory(_viv_directory_scan);
    _viv_free_directory(_viv_directory_cache);

	_viv_clear_last();
	
	_viv_clear_preload_frames();
	_viv_clear();
	_viv_process_pending_clear();

	_viv_status_show(0);
	_viv_controls_show(0);
//	_viv_tooltip_hide();

	if (_viv_hwnd)
	{
		DestroyWindow(_viv_hwnd);
	}
	
	if (_viv_status_temp_text)
	{
		mem_free(_viv_status_temp_text);
	}
	
	_viv_nav_item_free_all();
	
	if (_viv_random)
	{
		mem_free(_viv_random);
	}
	
	if (_viv_hmenu)
	{
		DestroyMenu(_viv_hmenu);
	}

	if (_viv_about_hfont)
	{
		DeleteObject(_viv_about_hfont);
	}

	if (_viv_mutex)
	{
		CloseHandle(_viv_mutex);
	}

	_viv_playlist_clearall();
	_viv_reply_clear_all();

	if (os_GdiplusShutdown)
	{
		os_GdiplusShutdown(os_GdiplusToken);
	}

	if (_viv_stobject_hmodule)
	{
		FreeLibrary(_viv_stobject_hmodule);
	}
	
	CoUninitialize();
	
	DeleteCriticalSection(&_viv_cs);

	if (_viv_last_open_file)
	{
		mem_free(_viv_last_open_file);
	}

	if (_viv_last_open_folder)
	{
		mem_free(_viv_last_open_folder);
	}

	mem_free(_viv_load_fd);
	mem_free(_viv_frame_fd);
	mem_free(_viv_last_fd);
	mem_free(_viv_preload_fd);
	mem_free(_viv_current_fd);
	
	mem_free(_viv_dst_zoom_values);
	
	_viv_key_clear_all(_viv_key_list);
	mem_free(_viv_key_list);
	
	os_kill();

#ifdef _DEBUG
	mem_debug();
#endif	
}


static int _viv_main(int nCmdShow)
{
    fyto_force_light_app_mode();
    if(fyto_is_setup_sample_launch())return 0;
    fyto_text_initialize();
    // Startup splash disabled by user preference.
	if (_viv_init(nCmdShow))
	{
        fyto_first_run(_viv_hwnd);
        fyto_frame_hook_install();
        /* The first frame must already carry the themed chrome: without this the
           window shows one dark frame before the theme reaches the title row. */
        _viv_apply_theme();
        title_paint(_viv_hwnd);
        _viv_wheel_hook_install();

		for(;;)
		{
			// Main message loop:
			for(;;)
			{
				MSG msg;
				
				if (!PeekMessage(&msg,0,0,0,PM_REMOVE)) break;
				
//				debug_printf("MSG %u %u %u\n",msg.message,msg.wParam,msg.lParam);
				
				if (msg.message == WM_QUIT) goto exit;
				
				if (!_viv_is_msg(&msg))
				{
					TranslateMessage(&msg);
					DispatchMessage(&msg);
				}
			}
			
			WaitMessage();
		}
		
	exit:
		
		_viv_kill();
	}
    _viv_wheel_hook_remove();
    fyto_text_shutdown();

	return 0;
}


// Wheel over fyto's own windows while fyto is the foreground window.
// The wheel already reaches us by itself when the cursor is over our window, so
// this only has to cover our own popups/menus that sit outside our rectangle.
// A low-level hook is global: anything aimed at another application, the
// taskbar or another monitor must never be swallowed, so we only steal the
// event when the cursor is over a window of this very process.
static HHOOK _viv_wheel_hook;
static LRESULT CALLBACK _viv_wheel_hook_proc(int code,WPARAM wparam,LPARAM lparam)
{
    MSLLHOOKSTRUCT *ms;
    HWND target;
    DWORD target_pid;
    RECT r;

    if(code!=HC_ACTION || wparam!=WM_MOUSEWHEEL || !_viv_hwnd)return CallNextHookEx(NULL,code,wparam,lparam);

    ms=(MSLLHOOKSTRUCT *)lparam;

    if(GetForegroundWindow()!=_viv_hwnd)return CallNextHookEx(NULL,code,wparam,lparam);

    target=WindowFromPoint(ms->pt);
    if(target)
    {
        target_pid=0;
        GetWindowThreadProcessId(target,&target_pid);

        // another application, the taskbar or another monitor: not ours to take.
        if(target_pid!=GetCurrentProcessId())return CallNextHookEx(NULL,code,wparam,lparam);

        // our own main window: the system already delivers this one to us.
        if(target==_viv_hwnd)return CallNextHookEx(NULL,code,wparam,lparam);
    }

    if(GetWindowRect(_viv_hwnd,&r) && PtInRect(&r,ms->pt))return CallNextHookEx(NULL,code,wparam,lparam);

    PostMessageW(_viv_hwnd,WM_MOUSEWHEEL,MAKEWPARAM(0,(UINT)(SHORT)HIWORD(ms->mouseData)),MAKELPARAM(ms->pt.x,ms->pt.y));
    return 1;
}
static void _viv_wheel_hook_install(void)
{
    if(!_viv_wheel_hook)_viv_wheel_hook=SetWindowsHookExW(WH_MOUSE_LL,_viv_wheel_hook_proc,GetModuleHandleW(NULL),0);
}
static void _viv_wheel_hook_remove(void)
{
    if(_viv_wheel_hook){UnhookWindowsHookEx(_viv_wheel_hook);_viv_wheel_hook=NULL;}
}

int APIENTRY WinMain(HINSTANCE hInstance,HINSTANCE hPrevInstance,LPSTR lpCmdLine,int nShowCmd)
{

	return _viv_main(nShowCmd);
}

int __cdecl main(int argc,char **argv)
{
	return _viv_main(SW_SHOW);
}

static int _viv_compare_id(const WIN32_FIND_DATA *a,const WIN32_FIND_DATA *b)
{
	if (a->dwReserved0 < b->dwReserved0)
	{
		return -1;
	}
	
	if (a->dwReserved0 > b->dwReserved0)
	{
		return 1;
	}
	
	if (a->dwReserved1 < b->dwReserved1)
	{
		return -1;
	}
	
	if (a->dwReserved1 > b->dwReserved1)
	{
		return 1;
	}
	
	return 0;	
}

static int _viv_fd_compare_name(const WIN32_FIND_DATA *a,const WIN32_FIND_DATA *b)
{
	int ret;
	const wchar_t *afilename;
	const wchar_t *bfilename;
	DWORD dwCmpFlags;
	
	dwCmpFlags = SORT_STRINGSORT|NORM_IGNORECASE;
	
	if (os_is_windows_7_or_later())
	{
		// #define SORT_DIGITSASNUMBERS      0x00000008  // use digits as numbers sort method
		dwCmpFlags |= 0x00000008;
	}

	afilename = string_get_filename_part(a->cFileName);
	bfilename = string_get_filename_part(b->cFileName);

	ret = CompareString(LOCALE_USER_DEFAULT,dwCmpFlags,afilename,string_length(afilename),bfilename,string_length(bfilename));
	
	switch(ret)
	{
		case CSTR_LESS_THAN:	
			return -1;
			
		case CSTR_GREATER_THAN:
			return 1;
	}

	return _viv_compare_id(a,b);
}

static int _viv_fd_compare_path_and_name(const WIN32_FIND_DATA *a,const WIN32_FIND_DATA *b)
{
	int ret;
	DWORD dwCmpFlags;
	
	dwCmpFlags = SORT_STRINGSORT|NORM_IGNORECASE;
	
	if (os_is_windows_7_or_later())
	{
		// #define SORT_DIGITSASNUMBERS      0x00000008  // use digits as numbers sort method
		dwCmpFlags |= 0x00000008;
	}

	ret = CompareString(LOCALE_USER_DEFAULT,dwCmpFlags,a->cFileName,string_length(a->cFileName),b->cFileName,string_length(b->cFileName));
	
	switch(ret)
	{
		case CSTR_LESS_THAN:	
			return -1;
			
		case CSTR_GREATER_THAN:
			return 1;
	}

	return _viv_compare_id(a,b);
}

static int _viv_fd_compare_order(const WIN32_FIND_DATA *a, const WIN32_FIND_DATA *b, BYTE sort, BYTE ascending)
{
	int ret;
	
	ret = 0;
	
	switch (sort)
	{
		case CONFIG_NAV_SORT_NAME:
			ret = _viv_fd_compare_name(a,b);
			break;

		case CONFIG_NAV_SORT_FULL_PATH_AND_FILENAME:
			ret = _viv_fd_compare_path_and_name(a,b);
			break;

		case CONFIG_NAV_SORT_SIZE:
		{
			LARGE_INTEGER sizea;
			LARGE_INTEGER sizeb;
			
			sizea.HighPart = a->nFileSizeHigh;
			sizea.LowPart = a->nFileSizeLow;

			sizeb.HighPart = b->nFileSizeHigh;
			sizeb.LowPart = b->nFileSizeLow;

			if (sizea.QuadPart < sizeb.QuadPart)
			{
				ret = -1;
			}
			else
			if (sizea.QuadPart > sizeb.QuadPart)
			{
				ret = 1;
			}
			else
			{
				// Keep the name order stable when file sizes match.
				return _viv_fd_compare_name(a,b);
			}
			
			break;
		}

		case CONFIG_NAV_SORT_DATE_MODIFIED:
		{
			LARGE_INTEGER datea;
			LARGE_INTEGER dateb;
			
			datea.HighPart = a->ftLastWriteTime.dwHighDateTime;
			datea.LowPart = a->ftLastWriteTime.dwLowDateTime;

			dateb.HighPart = b->ftLastWriteTime.dwHighDateTime;
			dateb.LowPart = b->ftLastWriteTime.dwLowDateTime;

			if (datea.QuadPart < dateb.QuadPart)
			{
				ret = -1;
			}
			else
			if (datea.QuadPart > dateb.QuadPart)
			{
				ret = 1;
			}
			else
			{
				return _viv_fd_compare_name(a,b);
			}
			
			break;
		}

		case CONFIG_NAV_SORT_DATE_CREATED:
		{
			LARGE_INTEGER datea;
			LARGE_INTEGER dateb;
			
			datea.HighPart = a->ftCreationTime.dwHighDateTime;
			datea.LowPart = a->ftCreationTime.dwLowDateTime;

			dateb.HighPart = b->ftCreationTime.dwHighDateTime;
			dateb.LowPart = b->ftCreationTime.dwLowDateTime;

			if (datea.QuadPart < dateb.QuadPart)
			{
				ret = -1;
			}
			else
			if (datea.QuadPart > dateb.QuadPart)
			{
				ret = 1;
			}
			else
			{
				return _viv_fd_compare_name(a,b);
			}
			
			break;
		}
	}
	
	if (!ascending)
	{
		ret *= -1;
	}
	
	return ret;
}

static int _viv_fd_compare(const WIN32_FIND_DATA *a,const WIN32_FIND_DATA *b)
{
    return _viv_fd_compare_order(a, b, config_nav_sort, config_nav_sort_ascending);
}

static int _viv_next(int prev,int reset_slideshow_timer,int is_preload,int wait_for_current_load)
{
    if(!is_preload && _viv_wheel_navigation && *_viv_requested_fd.cFileName)os_copy_memory(_viv_current_fd,&_viv_requested_fd,sizeof(WIN32_FIND_DATA));
	int ret;

	ret = 1;
	
debug_printf("_viv_next %d %d\n",prev,is_preload);

	if (is_preload)
	{
		if (_viv_random)
		{
			// preloading not supported..
			return 0;
		}
	}
	else
	{
		_viv_last_is_prev = prev;
	}

//TODO: review -when enabled, viv fills unresponsive/sluggish.
// when disabled, viv can load multiple images when the 'up' key is released.
//wait_for_current_load = 0;

// NEVER use the preload, always go to disk to find the next real image.
// users expects the next image. Not the one we preloaded ages ago.
// 99% it will be the preloaded image anyway..

	if ((!is_preload) && (_viv_load_image_thread) && ((_viv_load_frame_count <= 1) || (_viv_load_image_terminate)) && (wait_for_current_load))
	{
		//_viv_open_preload();
		
		// still loading.
		// wait for current load to finish.
		return 0;
	}
	else
	if (_viv_random)
	{
		_viv_send_random_everything_search();
	}
	else
	{
		_viv_do_initial_shuffle();

		if (*_viv_current_fd->cFileName)
		{
			WIN32_FIND_DATA start_fd;
			WIN32_FIND_DATA best_fd;
			int got_start;
			int got_best;

			got_best = 0;
			got_start = 0;
			
			if (_viv_playlist_start)
			{
				_viv_playlist_t *d;
				
				d = _viv_playlist_start;
				
debug_printf("next %d\n",config_shuffle);

				if (config_shuffle)
				{
					int index;
					
					index = _viv_playlist_shuffle_index_from_fd(_viv_current_fd);
					
	debug_printf("cur %d %d\n",index,_viv_current_fd->dwReserved1);
					
					if (index != -1)
					{
						if (prev)
						{
							index--;
							if (index < 0)
							{
								index = _viv_playlist_count - 1;
							}
						}
						else
						{
							index++;
							if (index >= _viv_playlist_count)
							{
								index = 0;
							}
						}
					}
					else
					{
						if (prev)
						{
							index = _viv_playlist_count - 1;
						}
						else
						{
							index = 0;
						}
					}
					
					os_copy_memory(&best_fd,&_viv_playlist_shuffle_indexes[index]->fd,sizeof(WIN32_FIND_DATA));

					got_best = 1;
				}
				else
				{
					_viv_playlist_t *current_d;
					
					current_d = _viv_playlist_from_fd(_viv_current_fd);
	debug_printf("cur %d\n",current_d);
					
					while(d)
					{
						if (d != current_d)
						{
							int compare_ret;
							
							compare_ret = _viv_fd_compare(&d->fd,_viv_current_fd);

							if (compare_ret != 0)
							{
								if (prev)
								{
									if (compare_ret < 0)
									{
										if ((!got_best) || (_viv_fd_compare(&d->fd,&best_fd) > 0))
										{
											os_copy_memory(&best_fd,&d->fd,sizeof(WIN32_FIND_DATA));
											got_best = 1;
										}
									}
								}
								else
								{
									if (compare_ret > 0)
									{
										if ((!got_best) || (_viv_fd_compare(&d->fd,&best_fd) < 0))
										{
											os_copy_memory(&best_fd,&d->fd,sizeof(WIN32_FIND_DATA));
											got_best = 1;
										}
									}		
								}
							}
							
							// compare with start..
							if (prev)
							{
								if ((!got_start) || (_viv_fd_compare(&d->fd,&start_fd) > 0))
								{
									os_copy_memory(&start_fd,&d->fd,sizeof(WIN32_FIND_DATA));
									
									got_start = 1;
								}
							}
							else
							{
								if ((!got_start) || (_viv_fd_compare(&d->fd,&start_fd) < 0))
								{
									os_copy_memory(&start_fd,&d->fd,sizeof(WIN32_FIND_DATA));
									got_start = 1;
								}
							}					
						}
					
						d = d->next;
					}
	debug_printf("gotbest %d %d\n",got_best,got_start);
				}
			}
			else
			{
				WIN32_FIND_DATA fd;
				HANDLE h;
				wchar_t search_wbuf[STRING_SIZE];
				wchar_t path_wbuf[STRING_SIZE];

debug_printf("FIND next\n");
				
				string_get_path_part(path_wbuf,_viv_current_fd->cFileName);
				
				string_copy(search_wbuf,path_wbuf);
				string_cat_utf8(search_wbuf,(const utf8_t *)"\\*.*");
				
				h = FindFirstFile(search_wbuf,&fd);
				if (h != INVALID_HANDLE_VALUE)
				{
					for(;;)
					{
						if (_viv_is_valid_filename(&fd))
						{
							int compare_ret;
							
							fd.dwReserved0 = 0;
							fd.dwReserved1 = 0;
							
							compare_ret = _viv_fd_compare(&fd,_viv_current_fd);

							if (compare_ret != 0)
							{
								if (prev)
								{
									if (compare_ret < 0)
									{
										if ((!got_best) || (_viv_fd_compare(&fd,&best_fd) > 0))
										{
											string_path_combine(search_wbuf,path_wbuf,fd.cFileName);
											string_copy(fd.cFileName,search_wbuf);
											os_copy_memory(&best_fd,&fd,sizeof(WIN32_FIND_DATA));
											got_best = 1;
										}
									}
								}
								else
								{
									if (compare_ret > 0)
									{
										if ((!got_best) || (_viv_fd_compare(&fd,&best_fd) < 0))
										{
											string_path_combine(search_wbuf,path_wbuf,fd.cFileName);
											string_copy(fd.cFileName,search_wbuf);
											os_copy_memory(&best_fd,&fd,sizeof(WIN32_FIND_DATA));
											got_best = 1;
										}
									}		
								}
							}
							
							// compare with start..
							if (prev)
							{
								if ((!got_start) || (_viv_fd_compare(&fd,&start_fd) > 0))
								{
									string_path_combine(search_wbuf,path_wbuf,fd.cFileName);
									string_copy(fd.cFileName,search_wbuf);
									os_copy_memory(&start_fd,&fd,sizeof(WIN32_FIND_DATA));
									
									got_start = 1;
								}
							}
							else
							{
								if ((!got_start) || (_viv_fd_compare(&fd,&start_fd) < 0))
								{
									string_path_combine(search_wbuf,path_wbuf,fd.cFileName);
									string_copy(fd.cFileName,search_wbuf);
									os_copy_memory(&start_fd,&fd,sizeof(WIN32_FIND_DATA));
									got_start = 1;
								}
							}
						}
						
						if (!FindNextFile(h,&fd)) break;
					}

					FindClose(h);
				}
			}

			if (got_best)
			{
				_viv_open(&best_fd,is_preload);
			}
			else
			if (got_start && !_viv_wheel_navigation)
			{
				// don't open the same image again.
				debug_printf("%S %S\n",start_fd.cFileName,_viv_current_fd->cFileName);
				if (string_compare(start_fd.cFileName,_viv_current_fd->cFileName) != 0)
				{
					_viv_open(&start_fd,is_preload);
				}
			}
			else
			{
				// dont blank because we may not have a best or start because we only have one image 
				// (compare_ret != 0)
//				_viv_blank();
				ret = 0;
			}
		}
		else
		{
			_viv_home(0,is_preload);
		}
	}

	// reset slideshow timer.
	if (reset_slideshow_timer)
	{
		if (_viv_is_slideshow)
		{
			KillTimer(_viv_hwnd,VIV_ID_SLIDESHOW_TIMER);
			SetTimer(_viv_hwnd,VIV_ID_SLIDESHOW_TIMER,config_slideshow_rate,0);
		}
	}
	
	return ret;
}

static void _viv_home(int end,int is_preload)
{
	if (_viv_random)
	{
		_viv_send_random_everything_search();
	}
	else
	{
		WIN32_FIND_DATA best_fd;
		int got_best;
		
		got_best = 0;
		
		_viv_do_initial_shuffle();
		
		if (_viv_playlist_start)
		{
			if (config_shuffle)
			{
				int index;
				
				if (end)
				{
					index = _viv_playlist_count - 1;
				}
				else
				{
					index = 0;
				}
				
				os_copy_memory(&best_fd,&_viv_playlist_shuffle_indexes[index]->fd,sizeof(WIN32_FIND_DATA));

				got_best = 1;
			}
			else	
			{
				_viv_playlist_t *d;
				
				d = _viv_playlist_start;
				while(d)
				{
					if (end)
					{
						if ((!got_best) || (_viv_fd_compare(&d->fd,&best_fd) > 0))
						{
							os_copy_memory(&best_fd,&d->fd,sizeof(WIN32_FIND_DATA));
							got_best = 1;
						}
					}
					else
					{
						if ((!got_best) || (_viv_fd_compare(&d->fd,&best_fd) < 0))
						{
							os_copy_memory(&best_fd,&d->fd,sizeof(WIN32_FIND_DATA));
							got_best = 1;
						}		
					}					
				
					d = d->next;
				}
			}
		}
		else
		{
			HANDLE h;
			WIN32_FIND_DATA fd;
			wchar_t search_wbuf[STRING_SIZE];
			wchar_t path_wbuf[STRING_SIZE];
		
			if (*_viv_current_fd->cFileName)
			{
				string_get_path_part(path_wbuf,_viv_current_fd->cFileName);
			}
			else
			{
				GetCurrentDirectory(STRING_SIZE,path_wbuf);
			}
			
			string_copy(search_wbuf,path_wbuf);
			string_cat_utf8(search_wbuf,(const utf8_t *)"\\*.*");
		
			h = FindFirstFileExW(search_wbuf, FindExInfoBasic, &fd, FindExSearchNameMatch, NULL, FIND_FIRST_EX_LARGE_FETCH);
                if (h == INVALID_HANDLE_VALUE && GetLastError() == ERROR_INVALID_PARAMETER)
                    h = FindFirstFile(search_wbuf, &fd);
			
			if (h != INVALID_HANDLE_VALUE)
			{
				for(;;)
				{
					if (_viv_is_valid_filename(&fd))
					{
						fd.dwReserved0 = 0;
						fd.dwReserved1 = 0;
						
						if (end)
						{
							if ((!got_best) || (_viv_fd_compare(&fd,&best_fd) > 0))
							{
								string_path_combine(search_wbuf,path_wbuf,fd.cFileName);
								string_copy(fd.cFileName,search_wbuf);
								os_copy_memory(&best_fd,&fd,sizeof(WIN32_FIND_DATA));
								got_best = 1;
							}
						}
						else
						{
							if ((!got_best) || (_viv_fd_compare(&fd,&best_fd) < 0))
							{
								string_path_combine(search_wbuf,path_wbuf,fd.cFileName);
								string_copy(fd.cFileName,search_wbuf);
								os_copy_memory(&best_fd,&fd,sizeof(WIN32_FIND_DATA));
								got_best = 1;
							}		
						}
					}
					
					if (!FindNextFile(h,&fd)) break;
				}

				FindClose(h);
			}
		}
		
		if (got_best)
		{	
			_viv_open(&best_fd,is_preload);
		}
		else
		{
			if (is_preload)
			{
			}
			else
			{
				_viv_blank();
			}
		}
	}

	// reset slideshow timer.
	if (_viv_is_slideshow)
	{
		KillTimer(_viv_hwnd,VIV_ID_SLIDESHOW_TIMER);
		SetTimer(_viv_hwnd,VIV_ID_SLIDESHOW_TIMER,config_slideshow_rate,0);
	}
}

static int _viv_is_valid_filename(WIN32_FIND_DATA *fd)
{
	if (!(fd->dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
	{
		const wchar_t *s;
		const wchar_t *e;
		
		e = 0;
		s = fd->cFileName;
		
		while(*s)
		{
			if (*s == '.')
			{
				e = s + 1;
			}
			
			s++;
		}

		if (e)
		{
			int exti;
			
			for(exti=0;exti<_VIV_ASSOCIATION_COUNT;exti++)
			{
				if (string_icompare_lowercase_ascii(e,_viv_association_extensions[exti]) == 0) 
				{
					return 1;
				}
			}
		}
	}
	
	return 0;		
}

static int _viv_is_msg(MSG *msg)
{
  	switch (msg->message)
	{
		case WM_XBUTTONDOWN:
		case WM_XBUTTONDBLCLK:
		case WM_NCXBUTTONDOWN:
		case WM_NCXBUTTONDBLCLK:

			switch(config_xbutton_action)
			{
				case 1:
					
					switch(HIWORD(msg->wParam))
					{
						case XBUTTON1:
							_viv_zoom_in(1,1,GET_X_LPARAM(msg->lParam),GET_Y_LPARAM(msg->lParam));
							break;

						case XBUTTON2:
							_viv_zoom_in(0,1,GET_X_LPARAM(msg->lParam),GET_Y_LPARAM(msg->lParam));
							break;
					}
					
					break;					

				case 2:
					
					switch(HIWORD(msg->wParam))
					{
						case XBUTTON1:
							_viv_next_manual(1,0);
							break;

						case XBUTTON2:
							_viv_next_manual(0,0);
							break;
					}
					
					break;
					
			}
			
			break;
				
		case WM_SYSKEYDOWN:
		case WM_KEYDOWN:
			
			{
				int key_flags;
			
				key_flags = _viv_get_current_key_mod_flags();
				
				if (msg->hwnd == _viv_hwnd || IsChild(_viv_hwnd,msg->hwnd))
				{
					int key_index;

/*
					if (msg->wParam == VK_MENU)
					{
						_viv_is_alt = 1;
						_viv_update_show_cursor();
						_viv_update_src_pixel(0,1);
					}
*/					
					if(key_flags==0 && msg->wParam=='1'){_viv_command(fyto_toggle_mode_command());return 1;}
                    if(key_flags==0 && msg->wParam=='A'){_viv_command(VIV_ID_VIEW_EXIF);return 1;}
                    // ESC cancels the current action first, then leaves fullscreen (pausing
                    // the slideshow), and only closes the viewer when nothing is left to cancel.
					if ((key_flags == 0) && (msg->wParam == VK_ESCAPE))
					{
						if (_viv_doing)
						{
							_viv_doing_cancel();
							
							return 1;
						}
						
						if (_viv_is_fullscreen)
						{
							_viv_toggle_fullscreen();
							
							// also pause slideshow
							if (_viv_is_slideshow)
							{
								_viv_pause();
							}
							
							return 1;
						}
						
						// Nothing left to cancel: closing is the last resort, so ESC still
						// works as "close" from normal mode.
						PostMessage(_viv_hwnd,WM_CLOSE,0,0);
						
						return 1;
					}
					
					// find the key.
					for(key_index=0;key_index<_VIV_COMMAND_COUNT;key_index++)
					{
						config_key_t *k;
						
						k = _viv_key_list->start[key_index];
						while(k)
						{
							if ((k->key & CONFIG_KEYFLAG_MOD_MASK) == key_flags)
							{
								if ((k->key & CONFIG_KEYFLAG_VK_MASK) == msg->wParam)
								{
									_viv_command_with_is_key_repeat(_viv_commands[key_index].command_id,(msg->lParam & 0x40000000) ? 1 : 0);
									
									return 1;
								}
							}
							
							k = k->next;
						}
					}
				}
			}
			
			break;

/*			
		case WM_KEYUP:
		case WM_SYSKEYUP:
		
			if (msg->wParam == VK_MENU)
			{
				_viv_is_alt = 0;
				_viv_update_show_cursor();
				_viv_update_src_pixel(0,1);
			}
			break;
			*/
	}

	return 0;
}

static void _viv_view_set(int view_x,int view_y,int invalidate)
{
	RECT rect;
	int wide;
	int high;
	int rw;
	int rh;
	
	_viv_viewport_rect(&rect);
	wide = rect.right - rect.left;
	high = rect.bottom - rect.top;

	_viv_get_render_size(&rw,&rh);
/*		
		if (_viv_zoom_pos == 1)
		{
			if ((rw < _viv_image_wide) || (rw < _viv_image_wide))
			{
				rw = _viv_image_wide;
				rh = _viv_image_high;
			}
		}
*/

	{
		int rx;
		int ry;
			
		rx = (wide / 2) - (rw / 2) - view_x;
		ry = (high / 2) - (rh / 2) - view_y;

		if (config_keep_centered)
		{
			if (rw > wide)
			{
				if (rx > 0)
				{
					view_x = (wide / 2) - (rw / 2);
				}

				if (rx + rw < wide)
				{
					// rx = wide - rw;
					view_x = (wide / 2) - (rw / 2) - (wide - rw);
				}
			}
			else
			{
				view_x = 0;
			}
		
			if (rh > high)
			{
				if (ry > 0)
				{
					view_y = (high / 2) - (rh / 2);
				}

				if (ry + rh < high)
				{
					view_y = (high / 2) - (rh / 2) - (high - rh);
				}
			}
			else
			{
				view_y = 0;
			}
		}
		else
		{
		
			if (rx + rw - 1 < 0)
			{
				view_x = (wide / 2) - (rw / 2) + rw - 1;
			}
			
			if (rx > wide-1)
			{
				view_x = (wide / 2) - (rw / 2) - (wide-1);
			}
			
			if (ry + rh - 1 < 0)
			{
				view_y = (high / 2) - (rh / 2) + rh - 1;
			}
			
			if (ry > high-1)
			{
				view_y = (high / 2) - (rh / 2) - (high-1);
			}
			
		}
	}
	
	if (rw)
	{
		int rx;

		rx = (((_viv_dst_pos_x - 250) * (wide*2)) / 1000) - (rw / 2) - view_x;

		// make sure the multiple is done as __int64 to avoid overflows
		_viv_view_ix = (((wide / 2) - rx) * (__int64)_viv_image_wide) / (double)rw;
	}
	else
	{
		// don't set to 0, just use last value.
//		_viv_view_ix = 0.0;
	}

	if (rh)
	{
		int ry;

		ry = (((_viv_dst_pos_y - 250) * (high*2)) / 1000) - (rh / 2) - view_y;
		
		// make sure the multiple is done as __int64 to avoid overflows
		_viv_view_iy = (((high / 2) - ry) * (__int64)_viv_image_high) / (double)rh;
	}
	else
	{
		// don't set to 0, just use last value.
//		_viv_view_iy = 0;
	}

	if ((_viv_view_x != view_x) || (_viv_view_y != view_y))
	{
		_viv_view_x = view_x;
		_viv_view_y = view_y;

		if (invalidate)
		{
			InvalidateRect(_viv_hwnd,0,FALSE);
		}
	}

debug_printf("SETVIEW %d %d ix %d iy %d rw %d rh %d wide %d high %d\n",_viv_view_x,_viv_view_y,(int)(_viv_view_ix),(int)(_viv_view_iy),rw,rh,wide,high);

	_viv_toolbar_update_buttons();
}

static void _viv_toggle_fullscreen(void)
{
	DWORD style;
	int old_rw;
	int old_rh;
	int zoom_wide_array[_VIV_ZOOM_MAX];
	int zoom_high_array[_VIV_ZOOM_MAX];
	
	_viv_get_render_size(&old_rw,&old_rh);

	// precalculate all zoom levels for comparison later to find the zoom offset.
	{
		int backup_zoom;

		backup_zoom = _viv_zoom_pos;
		
		for(_viv_zoom_pos=0;_viv_zoom_pos<_VIV_ZOOM_MAX;_viv_zoom_pos++)
		{
			int rw;
			int rh;
			
			_viv_get_render_size(&rw,&rh);
			
			zoom_wide_array[_viv_zoom_pos] = rw;
			zoom_high_array[_viv_zoom_pos] = rh;
		}
		
		_viv_zoom_pos = backup_zoom;
	}
				
	_viv_prevent_on_size = 1;

debug_printf("toggle fullscreen %d\n",!_viv_is_fullscreen);

	style = GetWindowLong(_viv_hwnd,GWL_STYLE);
	
	_viv_1to1 = 0;
	
	if (_viv_is_fullscreen)
	{
		// set before restore
		// otherwise get_render_size will return the wrong size.
		_viv_is_fullscreen = 0;

		style |= WS_CAPTION | WS_THICKFRAME | WS_SYSMENU | WS_MINIMIZEBOX | WS_MAXIMIZEBOX;

		if (config_show_menu)	
		{
			SetMenu(_viv_hwnd,NULL);
		}
		else
		{
			SetMenu(_viv_hwnd,0);
		}
		
		_viv_status_show(config_show_status);
		_viv_controls_show(config_show_controls);
		
		SetWindowLong(_viv_hwnd,GWL_STYLE,style);

		SetWindowPos(_viv_hwnd,HWND_TOP,_viv_fullscreen_rect.left,_viv_fullscreen_rect.top,_viv_fullscreen_rect.right - _viv_fullscreen_rect.left,_viv_fullscreen_rect.bottom - _viv_fullscreen_rect.top,
            SWP_FRAMECHANGED|SWP_NOACTIVATE|(_viv_changing_frame?SWP_DEFERERASE:SWP_NOCOPYBITS));
	
		if (_viv_fullscreen_is_maxed)
		{	
			ShowWindow(_viv_hwnd,SW_MAXIMIZE);
		}
		
		_viv_zoom_pos += _viv_fullscreen_zoom_offset;
		_viv_zoom_pos = _viv_clamp_zoom_pos(_viv_zoom_pos);
	}
	else
	{
		RECT monitor_rect;
			
		// set fullscreen before we resize.
		_viv_is_fullscreen = 1;
			
		os_MonitorRectFromWindow(_viv_hwnd,1,&monitor_rect);
		
		SetWindowLong(_viv_hwnd,GWL_STYLE,style & ~(WS_CAPTION|WS_THICKFRAME));
		
		_viv_fullscreen_is_maxed = IsZoomed(_viv_hwnd);
		if (_viv_fullscreen_is_maxed)
		{
			ShowWindow(_viv_hwnd,SW_SHOWNORMAL);
		}
		
		GetWindowRect(_viv_hwnd,&_viv_fullscreen_rect);
		
		SetMenu(_viv_hwnd,0);
		_viv_status_show(0);
		_viv_controls_show(config_show_controls);

		SetWindowPos(_viv_hwnd,HWND_TOP,monitor_rect.left,monitor_rect.top,monitor_rect.right - monitor_rect.left,monitor_rect.bottom - monitor_rect.top,SWP_FRAMECHANGED|SWP_NOACTIVATE|SWP_NOCOPYBITS);

		_viv_prevent_on_deactivate = 1;

		// create a dummy fullscreen window and destroy it immediately
		// this window is created fullscreen correctly, and when our normal window gains focus it will keep the fullscreen setting (no taskbar)
		// without this dummy window, sometimes the taskbar will not disappear.
		
		{
			HWND fullscreen_hwnd;
			
			// Initialize global strings
			os_RegisterClassEx(
				0,
				_viv_fullscreen_proc,
				0,
				LoadCursor(NULL,IDC_ARROW),
				(HBRUSH)(COLOR_BTNFACE+1),
				"_VIV_FULLSCREEN",
				0);

			fullscreen_hwnd = os_CreateWindowEx(
				WS_EX_TOOLWINDOW,
				"_VIV_FULLSCREEN",
				"fyto",
				WS_POPUP|WS_VISIBLE,
				monitor_rect.left,monitor_rect.top,monitor_rect.right - monitor_rect.left,monitor_rect.bottom - monitor_rect.top,
				0,0,os_hinstance,NULL);

			SetForegroundWindow(fullscreen_hwnd);

			DestroyWindow(fullscreen_hwnd);
		}

		// find zoom offset.
		{
			int zoom_index;
			
			_viv_fullscreen_zoom_offset = 0;
			
			if (config_fullscreen_fill_window)
			{
				for(zoom_index=0;zoom_index<_VIV_ZOOM_MAX;zoom_index++)
				{
					// debug_printf("%d %d\n",zoom_wide_array[zoom_index] , monitor_rect.right - monitor_rect.left);
				
					if ((zoom_wide_array[zoom_index] > monitor_rect.right - monitor_rect.left) || (zoom_high_array[zoom_index] > monitor_rect.bottom - monitor_rect.top))
					{
						break;
					}
							
					_viv_fullscreen_zoom_offset = zoom_index;
				}	
				
				if (_viv_fullscreen_zoom_offset > _viv_zoom_pos)
				{
					_viv_fullscreen_zoom_offset = _viv_zoom_pos;
				}
			}
			else
			if (config_fill_window)
			{
				int backup_zoom_pos;
				
				backup_zoom_pos = _viv_zoom_pos;
				
				for(_viv_zoom_pos=0;_viv_zoom_pos<_VIV_ZOOM_MAX;_viv_zoom_pos++)
				{
					int rw;
					int rh;
					
					_viv_get_render_size(&rw,&rh);
					
					// debug_printf("%d %d\n",zoom_wide_array[zoom_index] , monitor_rect.right - monitor_rect.left);
				
					if ((rw > old_rw) || (rh > old_rh))
					{
						break;
					}
							
					_viv_fullscreen_zoom_offset = -_viv_zoom_pos;
				}

				_viv_zoom_pos = backup_zoom_pos;
				
				if (_viv_fullscreen_zoom_offset < -(_VIV_ZOOM_MAX-1-_viv_zoom_pos))
				{
					_viv_fullscreen_zoom_offset = -(_VIV_ZOOM_MAX-1-_viv_zoom_pos);
				}
			}
			
//			debug_printf("ZOOM OFFSET %d\n",_viv_fullscreen_zoom_offset);
		}
	
		_viv_zoom_pos -= _viv_fullscreen_zoom_offset;
		_viv_zoom_pos = _viv_clamp_zoom_pos(_viv_zoom_pos);
		
		_viv_prevent_on_deactivate = 0;
	}
	
	_viv_prevent_on_size = 0;

	_viv_on_size();
    if(!_viv_is_fullscreen)_viv_fit_image_window();
	
//	InvalidateRect(_viv_hwnd,0,FALSE);

	// update mouseover
	// so we show the cursor corectly in
	// _viv_update_show_cursor
	{
		POINT cursor_pt;
		HWND hwnd_mouseover;
		int is_mouseover;
		
		GetCursorPos(&cursor_pt);
		is_mouseover = 0;
		
		hwnd_mouseover = WindowFromPoint(cursor_pt);
		if (hwnd_mouseover == _viv_hwnd)
		{
			RECT client_rect;
			
			ScreenToClient(_viv_hwnd,&cursor_pt);
			
			_viv_viewport_rect(&client_rect);
			
			if (PtInRect(&client_rect,cursor_pt))
			{
				is_mouseover = 1;
			}
		}
		
		_viv_is_mouseover = is_mouseover;
	}

	_viv_update_show_cursor();
}

static void _viv_slideshow(void)
{
	if (_viv_file_not_found)
	{
		return;
	}
	
	if (!_viv_is_fullscreen)
	{
		_viv_toggle_fullscreen();
	}
	
	if (!_viv_is_slideshow)
	{
		SetTimer(_viv_hwnd,VIV_ID_SLIDESHOW_TIMER,config_slideshow_rate,0);
		
		_viv_is_slideshow = 1;
		_viv_status_update();
		_viv_toolbar_update_buttons();
		_viv_update_ontop();
		_viv_update_prevent_sleep();
	}
}

static void _viv_render_size_in_area(int wide,int high,int fill_window,int *prw,int *prh)
{
	int rw;
	int rh;
	int max_zoom_wide;
	int max_zoom_high;
	
	if (!((_viv_image_wide) && (_viv_image_high)))
	{
		*prw = 0;
		*prh = 0;
		
		return;
	}
	

	
	if (!((wide) && (high)))
	{
		*prw = 0;
		*prh = 0;
		
		return;
	}

	if ((_viv_1to1) || (_viv_doing == _VIV_DOING_1TO1SCROLL))
	{
		*prw = _viv_image_wide;
		*prh = _viv_image_high;
		
		return;
	}
			
 if (_viv_explicit_fit)
 {
  if ((__int64)wide * _viv_image_high <= (__int64)high * _viv_image_wide)
  { rw = wide; rh = (int)((__int64)wide * _viv_image_high / _viv_image_wide); }
  else
  { rh = high; rw = (int)((__int64)high * _viv_image_wide / _viv_image_high); }
  if (rw > _viv_image_wide || rh > _viv_image_high) { rw = _viv_image_wide; rh = _viv_image_high; }
  *prw = rw > 0 ? rw : 1;
  *prh = rh > 0 ? rh : 1;
  return;
 }

	_viv_display_fit_box(wide, high, (int)_viv_image_wide, (int)_viv_image_high,
		fill_window, config_keep_aspect_ratio, config_allow_shrinking, &rw, &rh);
	if (config_keep_aspect_ratio)
	{
		if (rw > _viv_image_wide)
		{
			max_zoom_wide = rw * 16;
		}
		else
		{
			max_zoom_wide = _viv_image_wide * 16;
		}
		
		if (rh > _viv_image_high)
		{
			max_zoom_high = rh * 16;
		}
		else
		{
			max_zoom_high = _viv_image_high * 16;
		}
	}
	else
	{
		max_zoom_wide = rw * 16;
		max_zoom_high = rh * 16;
	}
/*
	if (max_zoom_wide < _viv_image_wide)
	{
		max_zoom_wide = _viv_image_wide;
	}
	
	if (max_zoom_high < _viv_image_high)
	{
		max_zoom_high = _viv_image_high;
	}
	*/
	if (_viv_zoom_pos)
	{
		rw = rw + (int)((max_zoom_wide - rw) * _viv_zoom_presets[_viv_zoom_pos]);
		rh = rh + (int)((max_zoom_high - rh) * _viv_zoom_presets[_viv_zoom_pos]);
	}
	
	*prw = rw;
	*prh = rh;
}

static void _viv_get_render_size(int *prw,int *prh)
{
    RECT rect;_viv_viewport_rect(&rect);
    int fill_window=_viv_is_fullscreen?config_fullscreen_fill_window:config_fill_window;
    _viv_render_size_in_area(rect.right-rect.left,rect.bottom-rect.top,fill_window,prw,prh);
}

static void _viv_set_custom_rate(void)
{
	if (DialogBox(os_hinstance,MAKEINTRESOURCE(IDD_CUSTOM_RATE),_viv_hwnd,_viv_custom_rate_proc))
	{
		switch(config_slideshow_custom_rate_type)
		{
			case 0:
				config_slideshow_rate = config_slideshow_custom_rate;
				break;
		
			case 1: 
				config_slideshow_rate = config_slideshow_custom_rate * 1000;
				break;
				
			case 2: 
				config_slideshow_rate = config_slideshow_custom_rate * 1000 * 60;
				break;
		}
		
		if (config_slideshow_rate < 1)
		{
			config_slideshow_rate = 1;
		}
		
		if (_viv_is_slideshow)
		{
			KillTimer(_viv_hwnd,VIV_ID_SLIDESHOW_TIMER);

			SetTimer(_viv_hwnd,VIV_ID_SLIDESHOW_TIMER,config_slideshow_rate,0);
		}			

		_viv_status_update_slideshow_rate();
	}
}

static void _viv_set_rate(int rate)
{
	config_slideshow_rate = rate;
	
	if (_viv_is_slideshow)
	{
		KillTimer(_viv_hwnd,VIV_ID_SLIDESHOW_TIMER);

		SetTimer(_viv_hwnd,VIV_ID_SLIDESHOW_TIMER,config_slideshow_rate,0);
	}			

	_viv_status_update_slideshow_rate();
}

static void _viv_check_menus(HMENU hmenu)
{
	int is_slideshow;
	int fill_window;
	int rw;
	int rh;
	int slideshow_rate_id;
	UINT is_image_enabled;
	
	is_slideshow = 0;

	if (_viv_is_fullscreen)
	{
		if (_viv_is_slideshow)
		{	
			is_slideshow = 1;
			_viv_status_update();
			_viv_toolbar_update_buttons();
			_viv_update_ontop();
		}
		
		fill_window = config_fullscreen_fill_window;
	}
	else
	{
		fill_window = config_fill_window;
	}
				
	_viv_get_render_size(&rw,&rh);
	
	is_image_enabled = ((*_viv_current_fd->cFileName) && (!_viv_file_not_found) && (!_viv_load_failed)) ? MF_ENABLED : MF_DISABLED;

	EnableMenuItem(hmenu,VIV_ID_FILE_CLOSE,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_EDIT_COPY,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_EDIT_COPY_FILENAME,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_EDIT_COPY_IMAGE,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_EDIT_COPY_TO,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_EDIT_CUT,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_FILE_DELETE,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_FILE_EDIT,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_EDIT_MOVE_TO,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_FILE_OPEN_FILE_LOCATION,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_FILE_PREVIEW,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_FILE_PRINT,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_FILE_PROPERTIES,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_FILE_SET_DESKTOP_WALLPAPER,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_FILE_RENAME,is_image_enabled);

	EnableMenuItem(hmenu,VIV_ID_EDIT_ROTATE_270,is_image_enabled);
	EnableMenuItem(hmenu,VIV_ID_EDIT_ROTATE_90,is_image_enabled);
//	EnableMenuItem(hmenu,VIV_ID_SLIDESHOW_PAUSE,is_image_enabled);

	CheckMenuRadioItem(hmenu,VIV_ID_VIEW_PRESET_1,VIV_ID_VIEW_PRESET_3,(config_show_caption||config_show_controls||config_show_status||config_show_menu)?VIV_ID_VIEW_PRESET_3:VIV_ID_VIEW_PRESET_1,MF_BYCOMMAND);
	CheckMenuItem(hmenu,VIV_ID_VIEW_EXIF,config_show_exif ? MF_CHECKED : MF_UNCHECKED);
	CheckMenuItem(hmenu,VIV_ID_VIEW_CAPTION,config_show_caption ? MF_CHECKED : MF_UNCHECKED);
	CheckMenuItem(hmenu,VIV_ID_VIEW_THICKFRAME,config_show_thickframe ? MF_CHECKED : MF_UNCHECKED);
	CheckMenuItem(hmenu,VIV_ID_VIEW_MENU,config_show_menu ? MF_CHECKED : MF_UNCHECKED);
	CheckMenuItem(hmenu,VIV_ID_VIEW_CONTROLS,config_show_controls ? MF_CHECKED : MF_UNCHECKED);
	CheckMenuItem(hmenu,VIV_ID_VIEW_STATUS,config_show_status ? MF_CHECKED : MF_UNCHECKED);
	CheckMenuItem(hmenu,VIV_ID_VIEW_ALLOW_SHRINKING,config_allow_shrinking ? MF_CHECKED : MF_UNCHECKED);
	CheckMenuItem(hmenu,VIV_ID_VIEW_KEEP_ASPECT_RATIO,config_keep_aspect_ratio ? MF_CHECKED : MF_UNCHECKED);
	CheckMenuItem(hmenu,VIV_ID_VIEW_FILL_WINDOW,fill_window ? MF_CHECKED : MF_UNCHECKED);
	CheckMenuItem(hmenu,VIV_ID_VIEW_1TO1,((rw == _viv_image_wide) && (rh == _viv_image_high)) ? MF_CHECKED : MF_UNCHECKED);
	CheckMenuItem(hmenu,VIV_ID_VIEW_FULLSCREEN,_viv_is_fullscreen ? MF_CHECKED : MF_UNCHECKED);
	CheckMenuItem(hmenu,VIV_ID_VIEW_SLIDESHOW,is_slideshow ? MF_CHECKED : MF_UNCHECKED);
	CheckMenuItem(hmenu,VIV_ID_VIEW_ONTOP_ALWAYS,config_ontop == 1 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_VIEW_ONTOP_WHILE_PLAYING_OR_ANIMATING,config_ontop == 2 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_VIEW_ONTOP_NEVER,config_ontop == 0 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_PAUSE,_viv_is_slideshow ? MF_CHECKED : MF_UNCHECKED);

	switch(config_slideshow_rate)
	{
		case 250: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_250; break;
		case 500: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_500; break;
		case 1000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_1000; break;
		case 2000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_2000; break;
		case 3000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_3000; break;
		case 4000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_4000; break;
		case 5000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_5000; break;
		case 6000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_6000; break;
		case 7000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_7000; break;
		case 8000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_8000; break;
		case 9000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_9000; break;
		case 10000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_10000; break;
		case 20000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_20000; break;
		case 30000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_30000; break;
		case 40000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_40000; break;
		case 50000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_50000; break;
		case 60000: slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_60000; break;

		default:
			slideshow_rate_id = VIV_ID_SLIDESHOW_RATE_CUSTOM;
			break;
	}

	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_250,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_250 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_500,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_500 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_1000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_1000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_2000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_2000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_3000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_3000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_4000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_4000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_5000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_5000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_6000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_6000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_7000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_7000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_8000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_8000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_9000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_9000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_10000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_10000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_20000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_20000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_30000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_30000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_40000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_40000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_50000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_50000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_60000,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_60000 ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_SLIDESHOW_RATE_CUSTOM,slideshow_rate_id == VIV_ID_SLIDESHOW_RATE_CUSTOM ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));

	CheckMenuItem(hmenu,VIV_ID_ANIMATION_PLAY_PAUSE,_viv_animation_play ? MF_CHECKED : MF_UNCHECKED);
	
	CheckMenuItem(hmenu,VIV_ID_NAV_SHUFFLE,config_shuffle ? MF_CHECKED : MF_UNCHECKED);
	
	CheckMenuItem(hmenu,VIV_ID_NAV_SORT_NAME,config_nav_sort == CONFIG_NAV_SORT_NAME ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_NAV_SORT_FULL_PATH,config_nav_sort == CONFIG_NAV_SORT_FULL_PATH_AND_FILENAME ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_NAV_SORT_SIZE,config_nav_sort == CONFIG_NAV_SORT_SIZE ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_NAV_SORT_DATE_MODIFIED,config_nav_sort == CONFIG_NAV_SORT_DATE_MODIFIED ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_NAV_SORT_DATE_CREATED,config_nav_sort == CONFIG_NAV_SORT_DATE_CREATED ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));

	CheckMenuItem(hmenu,VIV_ID_NAV_SORT_ASCENDING,config_nav_sort_ascending ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	CheckMenuItem(hmenu,VIV_ID_NAV_SORT_DESCENDING,(!config_nav_sort_ascending) ? (MF_CHECKED|MFT_RADIOCHECK) : (MF_UNCHECKED|MFT_RADIOCHECK));
	
	CheckMenuItem(hmenu,VIV_ID_VIEW_1TO1,((rw == _viv_image_wide) && (rh == _viv_image_high)) ? MF_CHECKED : MF_UNCHECKED);
}

static void _viv_delete(int permanently)
{
	if (*_viv_current_fd->cFileName)
	{
		SHFILEOPSTRUCT fo;
		WIN32_FIND_DATA fd;
		wchar_t filename_list[STRING_SIZE+1];
		
		string_copy_double_null(filename_list,_viv_current_fd->cFileName);
		os_copy_memory(&fd,_viv_current_fd,sizeof(WIN32_FIND_DATA));
		
		ZeroMemory(&fo,sizeof(SHFILEOPSTRUCT));
		fo.hwnd = _viv_hwnd;
		fo.wFunc = FO_DELETE;
		fo.pFrom = filename_list;
		fo.fFlags = permanently ? 0 : FOF_ALLOWUNDO;

		if (SHFileOperation(&fo) == 0)
		{
			if (!fo.fAnyOperationsAborted)
			{
				_viv_playlist_delete(&fd);
			
				if (!_viv_next(0,1,0,0))
				{
					_viv_blank();
				}
			}
		}
	}
}

static INT_PTR CALLBACK _viv_rename_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	if (msg == WM_INITDIALOG) { l10n_dialog(hwnd); }

	switch(msg)
	{
		case WM_INITDIALOG:
		{
			wchar_t name[STRING_SIZE];
			
			os_center_dialog(hwnd);
			
			string_copy(name,string_get_filename_part((wchar_t *)lParam));
			string_remove_extension(name);

			SetDlgItemText(hwnd,IDC_RENAME_OLD_EDIT,(wchar_t *)lParam);
			SetDlgItemText(hwnd,IDC_RENAME_EDIT,name);

			return TRUE;
		}
		
		case WM_COMMAND:
		
			switch(LOWORD(wParam))
			{
				case IDOK:
				{
					wchar_t old_filename[STRING_SIZE];
					wchar_t new_filename[STRING_SIZE];
					wchar_t path[STRING_SIZE];
					wchar_t new_full_path_and_filename[STRING_SIZE];
					wchar_t *ext;
					
					GetDlgItemText(hwnd,IDC_RENAME_OLD_EDIT,old_filename,STRING_SIZE);
					GetDlgItemText(hwnd,IDC_RENAME_EDIT,new_filename,STRING_SIZE);
					
					string_get_path_part(path,old_filename);
					ext = string_get_extension(old_filename);
					
					string_path_combine(new_full_path_and_filename,path,new_filename);
					if (*ext)
					{
						string_cat_utf8(new_full_path_and_filename,(const utf8_t *)".");
						string_cat(new_full_path_and_filename,ext);
					}
					
					if (string_compare(old_filename,new_full_path_and_filename) != 0)
					{
						SHFILEOPSTRUCT fo;
						
						wchar_t old_filename_list[STRING_SIZE+1];
						wchar_t new_filename_list[STRING_SIZE+1];
						
						string_copy_double_null(old_filename_list,old_filename);
						string_copy_double_null(new_filename_list,new_full_path_and_filename);
						
						ZeroMemory(&fo,sizeof(SHFILEOPSTRUCT));
						fo.hwnd = _viv_hwnd;
						fo.wFunc = FO_RENAME;
						fo.pFrom = old_filename_list;
						fo.pTo = new_filename_list;
						fo.fFlags = FOF_ALLOWUNDO;

						if (SHFileOperation(&fo) == 0)
						{
							if (!fo.fAnyOperationsAborted)
							{	
								// has the filename changed? slideshow could make this a different filename
								if (string_compare(old_filename,_viv_current_fd->cFileName) == 0)
								{
									// rename
									string_copy(_viv_current_fd->cFileName,new_full_path_and_filename);
									
									_viv_playlist_rename(old_filename,new_full_path_and_filename);

									if (wcscmp(_viv_presented_path(), old_filename) == 0)
                    string_copy(_viv_frame_fd->cFileName, new_full_path_and_filename);
                _viv_update_title();
                _viv_update_exif();
								}
							}
						}
					}

					EndDialog(hwnd,1);
					break;
				}

				case IDCANCEL:
					EndDialog(hwnd,0);
					break;
			}

			break;
	}
	
	return FALSE;
}

static void _viv_rename(void)
{
	if (*_viv_current_fd->cFileName)
	{
		DialogBoxParam(os_hinstance,MAKEINTRESOURCE(IDD_RENAME),_viv_hwnd,_viv_rename_proc,(LPARAM)_viv_current_fd->cFileName);
	}
}

static void _viv_copy(int cut)
{
	if (*_viv_current_fd->cFileName)
	{
		if (OpenClipboard(_viv_hwnd))
		{
			EmptyClipboard();
	
			_viv_set_clipboard_image();

			{
				HGLOBAL hmem;
				int wlen;
				
				wlen = string_length(_viv_current_fd->cFileName);
				
				hmem = GlobalAlloc(GMEM_MOVEABLE,(wlen + 1 + 1) * sizeof(wchar_t) + sizeof(DROPFILES));
				if (hmem)
				{
					DROPFILES *df;
					
					// build the dropfiles struct
					df = (DROPFILES *)GlobalLock(hmem);
					if (df)
					{
						df->pFiles = sizeof(DROPFILES);
						df->fWide = 1;
						df->fNC = 0;
						df->pt.x = 0;
						df->pt.y = 0;
						
						os_copy_memory(df+1,_viv_current_fd->cFileName,wlen * sizeof(wchar_t));
						((wchar_t *)(df + 1))[wlen] = 0;
						((wchar_t *)(df + 1))[wlen+1] = 0;

						GlobalUnlock(hmem);
					}

					// looking at example code,none seem to free hglobal.
					// apparently the system now owns the handle 
					SetClipboardData(CF_HDROP,hmem);
				}
			}
			
			{
				HGLOBAL hmem;
				
				hmem = GlobalAlloc(GMEM_MOVEABLE,sizeof(DWORD));
				if (hmem)
				{
					DWORD *effect;
					
					// build the dropfiles struct
					effect = (DWORD *)GlobalLock(hmem);
					if (effect)
					{
						*effect = cut ? DROPEFFECT_MOVE : (DROPEFFECT_COPY|DROPEFFECT_LINK);

						GlobalUnlock(hmem);
					}

					// looking at example code,none seem to free hglobal.
					// apparently the system now owns the handle 
					SetClipboardData(_viv_get_CF_PREFERREDDROPEFFECT(),hmem);
				}
			}
						
			CloseClipboard();
		}
	}
}

static void _viv_copy_filename(void)
{
	if (*_viv_current_fd->cFileName)
	{
		if (OpenClipboard(_viv_hwnd))
		{
			EmptyClipboard();
			
			{
				HGLOBAL hmem;
				int wlen;
				
				wlen = string_length(_viv_current_fd->cFileName);
				
				hmem = GlobalAlloc(GMEM_MOVEABLE,(wlen + 1) * sizeof(wchar_t));
				if (hmem)
				{
					wchar_t *wstring;
					
					// build the dropfiles struct
					wstring = (wchar_t *)GlobalLock(hmem);
					if (wstring)
					{
						os_copy_memory(wstring,_viv_current_fd->cFileName,wlen*sizeof(wchar_t));
						wstring[wlen] = 0;

						GlobalUnlock(hmem);
					}

					// looking at example code,none seem to free hglobal.
					// apparently the system now owns the handle 
					SetClipboardData(CF_UNICODETEXT,hmem);
				}
			}
			
			CloseClipboard();
		}
	}
}

static void _viv_set_clipboard_image(void)
{
	if (_viv_frame_count)
	{
		if (_viv_frames[_viv_frame_position].hbitmap)
		{
			HDC screen_hdc;
			
			screen_hdc = GetDC(0);
			if (screen_hdc)
			{
				HDC mem1_hdc;
				
				mem1_hdc = CreateCompatibleDC(screen_hdc);
				if (mem1_hdc)
				{
					HDC mem2_hdc;
					
					mem2_hdc = CreateCompatibleDC(screen_hdc);
					if (mem2_hdc)
					{
						HBITMAP mem1_hbitmap;

						mem1_hbitmap = CreateCompatibleBitmap(screen_hdc,_viv_image_wide,_viv_image_high);
						if (mem1_hbitmap)
						{
							HGDIOBJ last_mem1_hbitmap;
							HGDIOBJ last_mem2_hbitmap;
							
							last_mem1_hbitmap = SelectObject(mem1_hdc,mem1_hbitmap);
							last_mem2_hbitmap = SelectObject(mem2_hdc,_viv_frames[_viv_frame_position].hbitmap);
							
							BitBlt(mem1_hdc,0,0,_viv_image_wide,_viv_image_high,mem2_hdc,0,0,SRCCOPY);

							SelectObject(mem2_hdc,last_mem2_hbitmap);
							SelectObject(mem1_hdc,last_mem1_hbitmap);
							
							SetClipboardData(CF_BITMAP,mem1_hbitmap);
						}

						DeleteDC(mem2_hdc);
					}

					DeleteDC(mem1_hdc);
				}
				
				ReleaseDC(0,screen_hdc);
			}
		}
	}
}

static void _viv_copy_image(void)
{
	if (*_viv_current_fd->cFileName)
	{
		if (OpenClipboard(_viv_hwnd))
		{
			EmptyClipboard();
			
			_viv_set_clipboard_image();
			
			CloseClipboard();
		}
	}
}

static int _viv_is_key_state(int control,int shift,int alt)
{
	if (GetKeyState(VK_CONTROL) < 0)
	{
		if (!control) return 0;
	}
	else
	{
		if (control) return 0;
	}
	
	if (GetKeyState(VK_SHIFT) < 0)
	{
		if (!shift) return 0;
	}
	else
	{
		if (shift) return 0;
	}
	
	if (GetKeyState(VK_MENU) < 0)
	{
		if (!alt) return 0;
	}
	else
	{
		if (alt) return 0;
	}
	
	return 1;
}

static CLIPFORMAT _viv_get_CF_PREFERREDDROPEFFECT(void)
{
	if (!_viv_CF_PREFERREDDROPEFFECT)
	{
		_viv_CF_PREFERREDDROPEFFECT = RegisterClipboardFormat(CFSTR_PREFERREDDROPEFFECT);
	}
	
	return _viv_CF_PREFERREDDROPEFFECT;
}

static void _viv_pause(void)
{
/*
	if (_viv_file_not_found)
	{
		MessageBeep(MB_OK);
		return;
	}
*/	
	if (_viv_is_slideshow)
	{
		KillTimer(_viv_hwnd,VIV_ID_SLIDESHOW_TIMER);
		
		_viv_is_slideshow = 0;
	}
	else
	{
		SetTimer(_viv_hwnd,VIV_ID_SLIDESHOW_TIMER,config_slideshow_rate,0);
		
		_viv_is_slideshow = 1;
	}

	_viv_status_update();
	_viv_toolbar_update_buttons();
	_viv_update_ontop();
	_viv_update_prevent_sleep();
}

static void _viv_increase_rate(int dec)
{
	if (dec)	
	{
		int i;
		
		for(i=0;i<_VIV_SLIDESHOW_RATE_PRESET_COUNT;i++)
		{
			if (config_slideshow_rate > _viv_slideshow_rate_presets[_VIV_SLIDESHOW_RATE_PRESET_COUNT-i-1])
			{
				_viv_set_rate(_viv_slideshow_rate_presets[_VIV_SLIDESHOW_RATE_PRESET_COUNT-i-1]);
				
				break;
			}
		}
	}
	else
	{
		int i;
		
		for(i=0;i<_VIV_SLIDESHOW_RATE_PRESET_COUNT;i++)
		{
			if (config_slideshow_rate < _viv_slideshow_rate_presets[i])
			{
				_viv_set_rate(_viv_slideshow_rate_presets[i]);
				
				break;
			}
		}
	}

	_viv_status_update_slideshow_rate();
}

static void _viv_increase_animation_rate(int dec)
{
	if (dec)	
	{
		if (_viv_animation_rate_pos)
		{
			_viv_animation_rate_pos--;
		}
	}
	else
	{
		if (_viv_animation_rate_pos < _VIV_ANIMATION_RATE_MAX-1)
		{
			_viv_animation_rate_pos++;
		}
	}
	
	_viv_status_update_temp_animation_rate();
}

static void _viv_reset_animation_rate(void)
{
	_viv_animation_rate_pos = _VIV_ANIMATION_RATE_ONE;

	_viv_status_update_temp_animation_rate();
}

static void _viv_file_preview(void)
{
	if (*_viv_current_fd->cFileName)
	{
		os_shell_execute(_viv_hwnd,_viv_current_fd->cFileName,0,"preview",0);
	}
}

static void _viv_file_print(void)
{
    PRINTDLGW pd;
    DOCINFOW doc;
    HDC dc,src;
    HBITMAP bitmap;
    HGDIOBJ old;
    int page_w,page_h;
    int draw_w,draw_h;
    int x,y;

    if(!_viv_frame_count || !_viv_frames)return;
    bitmap=_viv_frames[_viv_frame_position].hbitmap;
    if(!bitmap)return;

    ZeroMemory(&pd,sizeof(pd));
    pd.lStructSize=sizeof(pd);
    pd.hwndOwner=_viv_hwnd;
    pd.Flags=PD_RETURNDC|PD_NOSELECTION|PD_NOPAGENUMS|PD_USEDEVMODECOPIES;
    if(!PrintDlgW(&pd))return;
    dc=pd.hDC;
    if(!dc){
        if(pd.hDevMode)GlobalFree(pd.hDevMode);
        if(pd.hDevNames)GlobalFree(pd.hDevNames);
        return;
    }
    src=CreateCompatibleDC(NULL);
    old=src?SelectObject(src,bitmap):NULL;
    if(old){
        page_w=GetDeviceCaps(dc,HORZRES);
        page_h=GetDeviceCaps(dc,VERTRES);
        draw_w=page_w;
        draw_h=MulDiv(draw_w,_viv_image_high,_viv_image_wide);
        if(draw_h>page_h){
            draw_h=page_h;
            draw_w=MulDiv(draw_h,_viv_image_wide,_viv_image_high);
        }
        x=(page_w-draw_w)/2;
        y=(page_h-draw_h)/2;
        ZeroMemory(&doc,sizeof(doc));
        doc.cbSize=sizeof(doc);
        doc.lpszDocName=L"fyto";
        if(StartDocW(dc,&doc)>0){
            if(StartPage(dc)>0){
                SetStretchBltMode(dc,HALFTONE);
                SetBrushOrgEx(dc,0,0,NULL);
                StretchBlt(dc,x,y,draw_w,draw_h,src,0,0,_viv_image_wide,_viv_image_high,SRCCOPY);
                EndPage(dc);
            }
            EndDoc(dc);
        }
        SelectObject(src,old);
    }
    if(src)DeleteDC(src);
    DeleteDC(dc);
    if(pd.hDevMode)GlobalFree(pd.hDevMode);
    if(pd.hDevNames)GlobalFree(pd.hDevNames);
}

static void _viv_file_set_desktop_wallpaper(void)
{
	if (*_viv_current_fd->cFileName)
	{
		if (!_viv_stobject_hmodule)
		{
			_viv_stobject_hmodule = LoadLibraryA("stobject.dll");
		}
		
		if (_viv_stobject_hmodule)
		{
			os_shell_execute(_viv_hwnd,_viv_current_fd->cFileName,0,"setdesktopwallpaper",0);
		}
	}
}

static void _viv_edit_rotate(int counterclockwise)
{
	if (*_viv_current_fd->cFileName)
	{
		// FIXME: we need to wait for image to load.
		if (_viv_frame_loaded_count == _viv_frame_count)
		{
			// this tends to fail if called too quickly after a previous call
			// can't seem to catch the error ..
			if (os_shell_execute(_viv_hwnd,_viv_current_fd->cFileName,1,counterclockwise ? "rotate270" : "rotate90",0))
			{
				int i;
				int temp;

				// rotate images in memory too
				
				for(i=0;i<_viv_frame_count;i++)
				{
					HBITMAP new_hbitmap;
					
					// i do the reverse to reverse the orientation.
					new_hbitmap = _viv_orientate_hbitmap(_viv_frames[i].hbitmap,counterclockwise ? 8 : 6);
					
					if (new_hbitmap)
					{
						DeleteObject(_viv_frames[i].hbitmap);
						
						_viv_frames[i].hbitmap = new_hbitmap;
                        _viv_frames[i].top_down = FALSE;
					}
					
					// delete mipmaps
					if (_viv_frames[i].mipmap)
					{
						_viv_mipmap_free(_viv_frames[i].mipmap);
						
						_viv_frames[i].mipmap = NULL;
					}
				}
				
				temp = _viv_image_wide;
				_viv_image_wide = _viv_image_high;
				_viv_image_high = temp;
				
				_viv_view_set(_viv_view_x,_viv_view_y,1);
				
				_viv_update_src_pixel(1,0);
				_viv_status_update();

				InvalidateRect(_viv_hwnd,0,FALSE);
			}
		}
	}
}

static void _viv_file_edit(void)
{
	if (*_viv_current_fd->cFileName)
	{
		os_shell_execute(_viv_hwnd,_viv_current_fd->cFileName,0,"edit",0);
	}
}

static void _viv_open_file_location(void)
{
	if (*_viv_current_fd->cFileName)
	{
		int openpathok;
		
		openpathok = 0;
		
		if (os_SHOpenFolderAndSelectItems)
		{
			wchar_t path_part[STRING_SIZE];
			ITEMIDLIST *folder_idlist;
			
			string_get_path_part(path_part,_viv_current_fd->cFileName);
		
			// if path_part_buf.buf is an empty string, os_ILCreateFromPath will
			// correctly return the desktop pidl (an empty pidl).
			folder_idlist = os_ILCreateFromPath(path_part);

		debug_printf("folder_idlist %p\n",folder_idlist);
			if (folder_idlist)
			{
				ITEMIDLIST *idlist;
				
				idlist = os_ILCreateFromPath(_viv_current_fd->cFileName);
		debug_printf("idlist %S %p\n",_viv_current_fd->cFileName,idlist);
				if (idlist)
				{
					HRESULT hres;
					
		debug_printf("ENTER os_SHOpenFolderAndSelectItems\n");
		
					hres = os_SHOpenFolderAndSelectItems(folder_idlist,1,(LPCITEMIDLIST *)&idlist,0);
					
		debug_printf("os_SHOpenFolderAndSelectItems %08x\n",hres);
					if (SUCCEEDED(hres))
					{
						openpathok = 1;
					}
					else
					if (hres == E_ABORT)
					{
						// aborted, QTBar after 10seconds.
						openpathok = 1;
					}

					CoTaskMemFree(idlist);
				}

				CoTaskMemFree(folder_idlist);
			}
		}
		
		if (!openpathok)
		{
			wchar_t path[STRING_SIZE];
			
			string_get_path_part(path,_viv_current_fd->cFileName);
			
			os_shell_execute(_viv_hwnd,path,0,NULL,NULL);
		}
	}
}


static void _viv_properties(void)
{
    const wchar_t *path;
    if(!*_viv_current_fd->cFileName)return;
    path=_viv_presented_path();
    if(!path || !*path)return;
    /* Runs the shell property sheet in this thread, so the caption hook can
       style it. ShellExecute "properties" hands it to explorer, which is why
       that window kept its dark frame. */
    SHObjectProperties(_viv_hwnd,SHOP_FILEPATH,path,NULL);
}

static void _viv_doing_cancel(void)
{
	if (_viv_doing)
	{
		int was_doing;
		
		was_doing = _viv_doing;
		
		_viv_doing = _VIV_DOING_NOTHING;
		
		if (was_doing == _VIV_DOING_MSCROLL)
		{
			ShowCursor(TRUE);
		}

		if (was_doing == _VIV_DOING_1TO1SCROLL)
		{
//			ShowCursor(TRUE);
			_viv_view_set(_viv_doing_x,_viv_doing_y,1);
			InvalidateRect(_viv_hwnd,0,FALSE);
		}
		
		ReleaseCapture();
	}
}

static const char *_viv_get_copydata_string(const char *p,const char *e,wchar_t *buf,int bufsize)
{
	wchar_t *d;
	
	d = buf;
	
	while(p + sizeof(wchar_t) <= e)
	{
		if (!*(wchar_t *)p)
		{
			p += sizeof(wchar_t);
			break;
		}
		
		if (bufsize > 1)
		{
			*d++ = *(wchar_t *)p;
			bufsize--;
		}
		
		p+=sizeof(wchar_t);
	}
	
	if (bufsize > 0)
	{
		*d = 0;
	}
	
	return p;
}


static void _viv_blank(void)
{
    _viv_directory_step_count = 0;
    _viv_navigation_in_flight = 0;
	_viv_clear();

	if (_viv_random)
	{
		mem_free(_viv_random);
		
		_viv_random = 0;
	}
	
	_viv_current_fd->cFileName[0] = 0;

	_viv_update_src_pixel(1,0);
	_viv_status_update();
	_viv_update_title();
	_viv_update_exif();
	
	// free all dropfiles
	_viv_playlist_clearall();

	_viv_start_first_frame();
	_viv_process_pending_clear();
}

static INT_PTR CALLBACK _viv_options_general_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	if (msg == WM_INITDIALOG) { l10n_dialog(hwnd); }

	switch(msg)
	{
		case WM_INITDIALOG:
		{
			int exti;

			SendDlgItemMessageW(hwnd,IDC_LANGUAGE,CB_ADDSTRING,0,(LPARAM)L"English");
			SendDlgItemMessageW(hwnd,IDC_LANGUAGE,CB_ADDSTRING,0,(LPARAM)L"\x7b80\x4f53\x4e2d\x6587");
			SendDlgItemMessageW(hwnd,IDC_LANGUAGE,CB_SETCURSEL,config_language,0);

			if (config_appdata) 
			{
				CheckDlgButton(hwnd,IDC_APPDATA,BST_CHECKED);
			}
			
			if (config_multiple_instances) 
			{
				CheckDlgButton(hwnd,IDC_MULTIPLE_INSTANCES,BST_CHECKED);
			}
			
			for(exti=0;exti<_VIV_ASSOCIATION_COUNT;exti++)
			{
				if (_viv_is_association(_viv_association_extensions[exti])) 
				{
					CheckDlgButton(hwnd,_viv_association_dlg_item_id[exti],BST_CHECKED);
				}
			}
			
			if (_viv_is_start_menu_shortcuts()) 
			{
				CheckDlgButton(hwnd,IDC_STARTMENU,BST_CHECKED);
			}
			
			return FALSE;
		}
			
		case WM_COMMAND:
		
			switch(LOWORD(wParam))
			{
				case IDC_STARTMENU:
				case IDC_APPDATA:
					_viv_options_update_sheild(GetParent(hwnd));
					break;
					
				case IDC_CHECKALL:
				case IDC_CHECKNONE:
				{
					UINT check;
					
					check = LOWORD(wParam) == IDC_CHECKALL ? BST_CHECKED : BST_UNCHECKED;
					
					CheckDlgButton(hwnd,IDC_BMP,check);
					CheckDlgButton(hwnd,IDC_GIF,check);
					CheckDlgButton(hwnd,IDC_ICO,check);
					CheckDlgButton(hwnd,IDC_JPEG,check);
					CheckDlgButton(hwnd,IDC_JPG,check);
					CheckDlgButton(hwnd,IDC_PNG,check);
					CheckDlgButton(hwnd,IDC_TIF,check);
					CheckDlgButton(hwnd,IDC_TIFF,check);
					CheckDlgButton(hwnd,IDC_WEBP,check);
					
					break;
				}
			}
					
			break;

	}
	
	return FALSE;
}

static void _viv_options_key_list_sel_change(HWND hwnd,int previous_key_index)
{
	int index;
	_viv_key_list_t *keylist;
	int key_count;

	keylist = (_viv_key_list_t *)GetWindowLongPtr(GetDlgItem(hwnd,IDC_COMMANDS_LIST),GWLP_USERDATA);
	
	index = ListBox_GetCurSel(GetDlgItem(hwnd,IDC_COMMANDS_LIST));
	
	ListBox_ResetContent(GetDlgItem(hwnd,IDC_KEYS_LIST));
	SetWindowRedraw(GetDlgItem(hwnd,IDC_KEYS_LIST),FALSE);
	
	key_count = 0;
	
	if (index != LB_ERR)
	{
		int command_index;
		config_key_t *key;
		
		command_index = ListBox_GetItemData(GetDlgItem(hwnd,IDC_COMMANDS_LIST),index);
		
		key = keylist->start[command_index];
		
		while(key)
		{
			wchar_t key_text[STRING_SIZE];
			int listbox_index;
			
			_viv_get_key_text(key_text,key->key);
			
			listbox_index = ListBox_AddString(GetDlgItem(hwnd,IDC_KEYS_LIST),key_text);
			
			if (listbox_index != LB_ERR)
			{
				ListBox_SetItemData(GetDlgItem(hwnd,IDC_KEYS_LIST),listbox_index,key->key);
			}

			key_count++;
			key = key->next;
		}
		
		EnableWindow(GetDlgItem(hwnd,IDC_ADD_KEY),TRUE);
		
		if (key_count)
		{
			EnableWindow(GetDlgItem(hwnd,IDC_EDIT_KEY),TRUE);
			EnableWindow(GetDlgItem(hwnd,IDC_REMOVE_KEY),TRUE);
			
			if ((previous_key_index == LB_ERR) || (previous_key_index > key_count - 1))
			{
				previous_key_index = key_count - 1;
			}
			
			ListBox_SetCurSel(GetDlgItem(hwnd,IDC_KEYS_LIST),previous_key_index);
		}
		else
		{
			EnableWindow(GetDlgItem(hwnd,IDC_EDIT_KEY),FALSE);
			EnableWindow(GetDlgItem(hwnd,IDC_REMOVE_KEY),FALSE);
		}
	}
	else
	{
		EnableWindow(GetDlgItem(hwnd,IDC_ADD_KEY),FALSE);
		EnableWindow(GetDlgItem(hwnd,IDC_EDIT_KEY),FALSE);
		EnableWindow(GetDlgItem(hwnd,IDC_REMOVE_KEY),FALSE);
	}

	SetWindowRedraw(GetDlgItem(hwnd,IDC_KEYS_LIST),TRUE);
}

static void _viv_options_remove_key(HWND hwnd)
{
	int index;
	_viv_key_list_t *keylist;

	keylist = (_viv_key_list_t *)GetWindowLongPtr(GetDlgItem(hwnd,IDC_COMMANDS_LIST),GWLP_USERDATA);
	
	index = ListBox_GetCurSel(GetDlgItem(hwnd,IDC_COMMANDS_LIST));
	
	if (index != LB_ERR)
	{
		int key_index;
		
		key_index = ListBox_GetCurSel(GetDlgItem(hwnd,IDC_KEYS_LIST));
		
		if (key_index != LB_ERR)
		{
			int command_index;
			WORD keyflags;
			
			command_index = ListBox_GetItemData(GetDlgItem(hwnd,IDC_COMMANDS_LIST),index);
			keyflags = ListBox_GetItemData(GetDlgItem(hwnd,IDC_KEYS_LIST),key_index);
			
			_viv_key_remove(keylist,command_index,keyflags);
			
			_viv_options_key_list_sel_change(hwnd,key_index);
		}
	}
}

static INT_PTR CALLBACK _viv_edit_key_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	if (msg == WM_INITDIALOG) { l10n_dialog(hwnd); }

	switch(msg)
	{
		case WM_INITDIALOG:
		{
			WNDPROC last_proc;
			wchar_t caption_wbuf[STRING_SIZE];
			
			os_center_dialog(hwnd);

			last_proc = (WNDPROC)SetWindowLongPtr(GetDlgItem(hwnd,IDC_EDIT_KEY_EDIT),GWLP_WNDPROC,(LONG_PTR)_viv_edit_key_edit_proc);
			SetWindowLongPtr(GetDlgItem(hwnd,IDC_EDIT_KEY_EDIT),GWLP_USERDATA,(LONG_PTR)last_proc);
			
			_viv_edit_key_set_key(GetDlgItem(hwnd,IDC_EDIT_KEY_EDIT),lParam);
			_viv_options_edit_key_changed(hwnd);
			
			string_printf(caption_wbuf,lParam ? l10n_text("Edit Keyboard Shortcut") : l10n_text("Add Keyboard Shortcut"));
			SetWindowText(hwnd,caption_wbuf);
			
			return FALSE;
		}
		
		case WM_COMMAND:
		
			switch(LOWORD(wParam))
			{
				case IDOK:
					EndDialog(hwnd,GetWindowLongPtr(hwnd,GWLP_USERDATA));
					break;
					
				case IDCANCEL:
					EndDialog(hwnd,0);
					break;
			}

			break;
	}
	
	return FALSE;
}

static void _viv_options_edit_key(HWND hwnd,int key_index)
{
	int index;
	_viv_key_list_t *keylist;

	keylist = (_viv_key_list_t *)GetWindowLongPtr(GetDlgItem(hwnd,IDC_COMMANDS_LIST),GWLP_USERDATA);
	
	index = ListBox_GetCurSel(GetDlgItem(hwnd,IDC_COMMANDS_LIST));
	
	if (index != LB_ERR)
	{
		WORD keyflags;
		
		if (key_index == LB_ERR)
		{
			keyflags = 0;
		}
		else
		{
			keyflags = ListBox_GetItemData(GetDlgItem(hwnd,IDC_KEYS_LIST),key_index);
		}
		
		keyflags = DialogBoxParam(os_hinstance,MAKEINTRESOURCE(IDD_EDIT_KEY),hwnd,_viv_edit_key_proc,keyflags);

		_viv_edit_key_remove_currently_used_by(keylist,keyflags);

		if (keyflags)
		{
			int command_index;

			command_index = ListBox_GetItemData(GetDlgItem(hwnd,IDC_COMMANDS_LIST),index);
			
			if (key_index == LB_ERR)
			{
				// new
				_viv_key_add(keylist,command_index,keyflags);
			}
			else
			{
				config_key_t *key;
				int keyi;
				
				// edit
				key = keylist->start[command_index];
				keyi = 0;
				
				while(key)
				{
					if (keyi == key_index)
					{
						key->key = keyflags;
						break;
					}
				
					keyi++;
					key = key->next;
				}
			}
			
			_viv_options_key_list_sel_change(hwnd,key_index);			
		}
	}
}

static INT_PTR CALLBACK _viv_options_controls_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	if (msg == WM_INITDIALOG) { l10n_dialog(hwnd); }

	switch(msg)
	{
		case WM_INITDIALOG:
		{
			os_ComboBox_AddString(hwnd,IDC_LEFTCLICKACTION,(const utf8_t *)l10n_text("Scroll"));
			os_ComboBox_AddString(hwnd,IDC_LEFTCLICKACTION,(const utf8_t *)l10n_text("Play/Pause Slideshow"));
			os_ComboBox_AddString(hwnd,IDC_LEFTCLICKACTION,(const utf8_t *)l10n_text("Play/Pause Animation"));
			os_ComboBox_AddString(hwnd,IDC_LEFTCLICKACTION,(const utf8_t *)l10n_text("Zoom In"));
			os_ComboBox_AddString(hwnd,IDC_LEFTCLICKACTION,(const utf8_t *)l10n_text("Next Image"));
			os_ComboBox_AddString(hwnd,IDC_LEFTCLICKACTION,(const utf8_t *)l10n_text("1:1 Scroll"));
			os_ComboBox_AddString(hwnd,IDC_LEFTCLICKACTION,(const utf8_t *)l10n_text("Scroll/Move Window"));
			ComboBox_SetCurSel(GetDlgItem(hwnd,IDC_LEFTCLICKACTION),config_left_click_action);
			
			os_ComboBox_AddString(hwnd,IDC_RIGHTCLICKACTION,(const utf8_t *)l10n_text("Context Menu"));
			os_ComboBox_AddString(hwnd,IDC_RIGHTCLICKACTION,(const utf8_t *)l10n_text("Zoom Out"));
			os_ComboBox_AddString(hwnd,IDC_RIGHTCLICKACTION,(const utf8_t *)l10n_text("Previous Image"));
			ComboBox_SetCurSel(GetDlgItem(hwnd,IDC_RIGHTCLICKACTION),config_right_click_action);
			
			os_ComboBox_AddString(hwnd,IDC_MOUSEWHEELACTION,(const utf8_t *)l10n_text("Zoom"));
			os_ComboBox_AddString(hwnd,IDC_MOUSEWHEELACTION,(const utf8_t *)l10n_text("Up: Previous, Down: Next"));
			os_ComboBox_AddString(hwnd,IDC_MOUSEWHEELACTION,(const utf8_t *)l10n_text("Up: Next, Down: Previous"));
			ComboBox_SetCurSel(GetDlgItem(hwnd,IDC_MOUSEWHEELACTION),config_mouse_wheel_action);
			os_ComboBox_AddString(hwnd,IDC_MIDDLECLICKACTION,l10n_text("Drag only"));
			os_ComboBox_AddString(hwnd,IDC_MIDDLECLICKACTION,l10n_text("Toggle Fit / 100%"));
			ComboBox_SetCurSel(GetDlgItem(hwnd,IDC_MIDDLECLICKACTION),config_middle_click_action);
			
			{
				int i;
				_viv_key_list_t *keylist;
				
				keylist = mem_alloc(sizeof(_viv_key_list_t));

				_viv_key_list_init(keylist);
				
				_viv_key_list_copy(keylist,_viv_key_list);
				
				SetWindowLongPtr(GetDlgItem(hwnd,IDC_COMMANDS_LIST),GWLP_USERDATA,(LONG_PTR)keylist);
				
				for(i=0;i<_VIV_COMMAND_COUNT;i++)
				{
					if (!(_viv_commands[i].flags & MF_POPUP))
					{
						if (!(_viv_commands[i].flags & MF_SEPARATOR))
						{
							if (!(_viv_commands[i].flags & MF_DELETE))
							{
								wchar_t command_name_wbuf[STRING_SIZE];
								int index;

								_viv_get_command_name(command_name_wbuf,i);
								
								index = ListBox_AddString(GetDlgItem(hwnd,IDC_COMMANDS_LIST),command_name_wbuf);
								if (index != LB_ERR)
								{
									ListBox_SetItemData(GetDlgItem(hwnd,IDC_COMMANDS_LIST),index,i);
								}
							}
						}
					}
				}
			}
			
			ListBox_SetCurSel(GetDlgItem(hwnd,IDC_COMMANDS_LIST),0);
			_viv_options_key_list_sel_change(hwnd,0);
			
			return FALSE;
		}
		
		case WM_COMMAND:

			switch(LOWORD(wParam))
			{
				case IDC_COMMANDS_LIST:
					if (HIWORD(wParam) == LBN_SELCHANGE) 
					{	
						_viv_options_key_list_sel_change(hwnd,0);
					}
					break;
					
				case IDC_REMOVE_KEY:
					_viv_options_remove_key(hwnd);
					break;
					
				case IDC_EDIT_KEY:
					_viv_options_edit_key(hwnd,ListBox_GetCurSel(GetDlgItem(hwnd,IDC_KEYS_LIST)));
					break;
					
				case IDC_ADD_KEY:
					_viv_options_edit_key(hwnd,LB_ERR);
					break;
			}
			break;
		
		case WM_DESTROY:
		{
			_viv_key_list_t *keylist;
			
			keylist = (_viv_key_list_t *)GetWindowLongPtr(GetDlgItem(hwnd,IDC_COMMANDS_LIST),GWLP_USERDATA);
			
			_viv_key_clear_all(keylist);
			mem_free(keylist);
			
			break;
		}
	}
	
	return FALSE;
}
static INT_PTR CALLBACK _viv_options_view_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	if (msg == WM_INITDIALOG) { l10n_dialog(hwnd); }

	switch(msg)
	{
		case WM_INITDIALOG:
			
			os_ComboBox_AddString(hwnd,IDC_COMBO1,(const utf8_t *)l10n_text("COLORONCOLOR (Performance)"));
			os_ComboBox_AddString(hwnd,IDC_COMBO1,(const utf8_t *)l10n_text("HALFTONE (Quality)"));
			
			if (config_shrink_blit_mode == CONFIG_SHRINK_BLIT_MODE_HALFTONE)
			{
				ComboBox_SetCurSel(GetDlgItem(hwnd,IDC_COMBO1),1);
			}
			else
			{
				ComboBox_SetCurSel(GetDlgItem(hwnd,IDC_COMBO1),0);
			}

			os_ComboBox_AddString(hwnd,IDC_COMBO2,(const utf8_t *)l10n_text("COLORONCOLOR (Performance)"));
			os_ComboBox_AddString(hwnd,IDC_COMBO2,(const utf8_t *)l10n_text("HALFTONE (Quality)"));
			
			if (config_mag_filter == CONFIG_MAG_FILTER_HALFTONE)
			{
				ComboBox_SetCurSel(GetDlgItem(hwnd,IDC_COMBO2),1);
			}
			else
			{
				ComboBox_SetCurSel(GetDlgItem(hwnd,IDC_COMBO2),0);
			}
					
			CheckDlgButton(hwnd,IDC_AUTO_ZOOM,config_auto_zoom ? BST_CHECKED : BST_UNCHECKED);
			
			os_ComboBox_AddString(hwnd,IDC_COMBO4,(const utf8_t *)"50%");
			os_ComboBox_AddString(hwnd,IDC_COMBO4,(const utf8_t *)"100%");
			os_ComboBox_AddString(hwnd,IDC_COMBO4,(const utf8_t *)"200%");
			os_ComboBox_AddString(hwnd,IDC_COMBO4,(const utf8_t *)l10n_text("Auto Fit"));
			ComboBox_SetCurSel(GetDlgItem(hwnd,IDC_COMBO4),config_auto_zoom_type);
			EnableWindow(GetDlgItem(hwnd,IDC_COMBO4),IsDlgButtonChecked(hwnd,IDC_AUTO_ZOOM) == BST_CHECKED);

			CheckDlgButton(hwnd,IDC_LOOP_ANIMATIONS_ONCE,config_loop_animations_once ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hwnd,IDC_PRELOAD_NEXT_IMAGE,config_preload_next ? BST_CHECKED : BST_UNCHECKED);
			CheckDlgButton(hwnd,IDC_CACHE_LAST_IMAGE,config_cache_last ? BST_CHECKED : BST_UNCHECKED);
			
			if (!ComboBox_GetCount(GetDlgItem(hwnd,IDC_THEME)))
			{
				ComboBox_AddString(GetDlgItem(hwnd,IDC_THEME),config_language?L"深色":L"Dark");
				ComboBox_AddString(GetDlgItem(hwnd,IDC_THEME),config_language?L"浅色":L"Light");
			}
			ComboBox_SetCurSel(GetDlgItem(hwnd,IDC_THEME),config_theme?1:0);
					
			return FALSE;
			
		case WM_DESTROY:	
			break;
		
		case WM_COMMAND:

			switch(LOWORD(wParam))
			{
				case IDC_AUTO_ZOOM:
				
					EnableWindow(GetDlgItem(hwnd,IDC_COMBO4),IsDlgButtonChecked(hwnd,IDC_AUTO_ZOOM) == BST_CHECKED);
				
					break; 
				
				case IDC_THEME:
					if (HIWORD(wParam) == CBN_SELCHANGE)
					{
						config_theme = (BYTE)(ComboBox_GetCurSel(GetDlgItem(hwnd,IDC_THEME)) == 1);
						/* _viv_apply_theme() already redraws the frame, the client
						   and every child synchronously; repeating the title paint
						   and the invalidations here redrew the whole window a
						   second time. */
						_viv_apply_theme();
						exif_set_background(_viv_exif_background());
					}
					break;
			}
			
			break;
	}
	
	return FALSE;
}

static INT_PTR CALLBACK _viv_options_about_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	if (msg == WM_INITDIALOG) { l10n_dialog(hwnd); }

	switch(msg)
	{
		case WM_COMMAND:

			switch(LOWORD(wParam))
			{
				case IDC_ABOUTPAGE_UPDATE:
					fyto_check_updates(GetParent(hwnd));
					break;

				case IDC_ABOUTPAGE_LICENSES:
					DialogBoxParamW(os_hinstance,MAKEINTRESOURCEW(60011),GetParent(hwnd),fyto_licenses_proc,0);
					break;

				case IDC_ABOUTPAGE_ABOUT:
					DialogBox(os_hinstance,MAKEINTRESOURCE(IDD_ABOUT),GetParent(hwnd),_viv_about_proc);
					break;
			}

			break;
	}

	return FALSE;
}

static void _viv_options_treeview_changed(HWND hwnd)
{
	TV_ITEM tvi;

	// get the current index
	tvi.hItem = TreeView_GetSelection(GetDlgItem(hwnd,IDC_TREE1));
	if (tvi.hItem)
	{
		int i;

		tvi.mask = TVIF_PARAM;
	    
		TreeView_GetItem(GetDlgItem(hwnd,IDC_TREE1),&tvi);
		
		ShowWindow(GetDlgItem(hwnd,_viv_options_tab_ids[tvi.lParam]),SW_SHOW);
		ShowWindow(GetDlgItem(hwnd,_viv_options_page_ids[tvi.lParam]),SW_SHOW);
		
		for(i=0;i<_VIV_OPTIONS_PAGE_COUNT;i++)
		{
			if (i != tvi.lParam)
			{
				ShowWindow(GetDlgItem(hwnd,_viv_options_tab_ids[i]),SW_HIDE);
				ShowWindow(GetDlgItem(hwnd,_viv_options_page_ids[i]),SW_HIDE);
			}
		}

		config_options_last_page = tvi.lParam;
	}
}

static void _viv_options_update_sheild(HWND hwnd)
{
//	int exti;
	int need_admin;
	HWND general_page;
	
	general_page = GetDlgItem(hwnd,VIV_ID_OPTIONS_GENERAL);
	
	need_admin = 0;
	/*
	for(exti=0;exti<_VIV_ASSOCIATION_COUNT;exti++)
	{
		if (IsDlgButtonChecked(general_page,_viv_association_dlg_item_id[exti]) == BST_CHECKED) 
		{
			if (!_viv_is_association(_viv_association_extensions[exti]))
			{
				need_admin = 1;
			}
		}
		else 
		{
			if (_viv_is_association(_viv_association_extensions[exti]))
			{
				need_admin = 1;
			}
		}
	}
*/
	if ((!!config_appdata) != (IsDlgButtonChecked(general_page,IDC_APPDATA) == BST_CHECKED)) 
	{
		need_admin = 1;
	}
	
	if ((IsDlgButtonChecked(general_page,IDC_STARTMENU) == BST_CHECKED) != !!_viv_is_start_menu_shortcuts()) 
	{
		need_admin = 1;
	}
	
	if ((need_admin) && (!os_is_admin()))
	{
		SendMessage(GetDlgItem(hwnd,IDOK),BCM_SETSHIELD,0,TRUE);
	}
	else
	{
		SendMessage(GetDlgItem(hwnd,IDOK),BCM_SETSHIELD,0,FALSE);
	}
}

static INT_PTR CALLBACK _viv_options_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	if (msg == WM_INITDIALOG) { l10n_dialog(hwnd); }

	switch(msg)
	{
		case WM_NOTIFY:

			switch(((NMHDR *)lParam)->idFrom)
			{
				case IDC_TREE1:

					switch(((NMHDR *)lParam)->code)
					{
						case TVN_SELCHANGEDA:
						case TVN_SELCHANGEDW:
						
							if (IsWindowVisible(hwnd))
							{
								_viv_options_treeview_changed(hwnd);
							}
							
							break;
					}
					
					break;
			}
			
			return 0;
			
		case WM_INITDIALOG:
		{
			os_center_dialog(hwnd);

			{
				int i;
				
				for(i=0;i<_VIV_OPTIONS_PAGE_COUNT;i++)
				{
					TV_INSERTSTRUCT tvitem;
					TCITEM tcitem;
					RECT rect;
					HWND page_hwnd;
					HTREEITEM hitem;
					wchar_t text_wbuf[STRING_SIZE];
					
					string_copy_utf8(text_wbuf,l10n_text(_viv_options_page_names[i]));
					
					// treeview
					tvitem.hInsertAfter = TVI_LAST;
					tvitem.hParent = TVI_ROOT;
					tvitem.item.mask = TVIF_TEXT | TVIF_PARAM;
					tvitem.item.lParam = i;
					tvitem.item.pszText = text_wbuf;
					
					hitem = TreeView_InsertItem(GetDlgItem(hwnd,IDC_TREE1),&tvitem);

					if (i == config_options_last_page) 
					{
						TreeView_Select(GetDlgItem(hwnd,IDC_TREE1),hitem,TVGN_CARET);
					}
					
					// tab
					string_copy_utf8(text_wbuf,l10n_text(_viv_options_page_names[i]));
					
					tcitem.mask = TCIF_TEXT;
					tcitem.pszText = text_wbuf;
					TabCtrl_InsertItem(GetDlgItem(hwnd,_viv_options_tab_ids[i]),0,&tcitem);

					// page
					GetClientRect(GetDlgItem(hwnd,IDC_PAGEPLACEHOLDER),&rect);
					MapWindowPoints(GetDlgItem(hwnd,IDC_PAGEPLACEHOLDER),hwnd,(LPPOINT)&rect,2);

					page_hwnd = CreateDialog(os_hinstance,MAKEINTRESOURCE(_viv_options_dialog_ids[i]),hwnd,_viv_options_page_procs[i]);
					SetWindowLong(page_hwnd,GWL_ID,_viv_options_page_ids[i]);
					
					if (os_EnableThemeDialogTexture)
					{
						os_EnableThemeDialogTexture(page_hwnd,ETDT_ENABLETAB);
					}

					SetWindowPos(page_hwnd,HWND_TOP,rect.left,rect.top,rect.right - rect.left,rect.bottom - rect.top,SWP_NOSIZE|SWP_NOACTIVATE);
				}
			}

			_viv_options_treeview_changed(hwnd);
			_viv_options_update_sheild(hwnd);

			return TRUE;
		}
		
		case WM_COMMAND:
		
			switch(LOWORD(wParam))
			{
				case IDOK:
				case IDCANCEL:
				
					if (LOWORD(wParam) == IDOK)
					{
						HWND general_page;
						HWND view_page;
						HWND controls_page;
						int old_shrink_blit_mode;
						int exti;
						COLORREF colorref;
						wchar_t params[STRING_SIZE];
						
						params[0] = 0;
						
						general_page = GetDlgItem(hwnd,VIV_ID_OPTIONS_GENERAL);
						view_page = GetDlgItem(hwnd,VIV_ID_OPTIONS_VIEW);
						controls_page = GetDlgItem(hwnd,VIV_ID_OPTIONS_CONTROLS);
						config_multiple_instances = 0;
						
						if (IsDlgButtonChecked(general_page,IDC_APPDATA) == BST_CHECKED) 
						{
							if (!config_appdata)
							{
								_viv_append_admin_param(params,(const utf8_t *)"appdata");
								config_appdata = 1;
							}
						}
						else
						{
							if (config_appdata)
							{
								_viv_append_admin_param(params,(const utf8_t *)"noappdata");

								config_appdata = 0;
							}
						}

						if (IsDlgButtonChecked(general_page,IDC_MULTIPLE_INSTANCES) == BST_CHECKED) 
						{
							config_multiple_instances = 1;
						}
						
						if (IsDlgButtonChecked(general_page,IDC_STARTMENU) == BST_CHECKED) 
						{
							if (!_viv_is_start_menu_shortcuts())
							{
								_viv_append_admin_param(params,(const utf8_t *)"startmenu");
							}
						}
						else
						{
							if (_viv_is_start_menu_shortcuts())
							{
								_viv_append_admin_param(params,(const utf8_t *)"nostartmenu");
							}
						}
						
						
						for(exti=0;exti<_VIV_ASSOCIATION_COUNT;exti++)
						{
							if (IsDlgButtonChecked(general_page,_viv_association_dlg_item_id[exti]) == BST_CHECKED) 
							{
								if (!_viv_is_association(_viv_association_extensions[exti]))
								{
									_viv_install_association_by_extension(_viv_association_extensions[exti],_viv_association_descriptions[exti],_viv_association_icon_locations[exti]);
								}
							}
							else 
							{
								if (_viv_is_association(_viv_association_extensions[exti]))
								{
									_viv_uninstall_association_by_extension(_viv_association_extensions[exti]);
								}
							}
						}
						
						old_shrink_blit_mode = config_shrink_blit_mode;
						
						config_left_click_action = ComboBox_GetCurSel(GetDlgItem(controls_page,IDC_LEFTCLICKACTION));
						config_right_click_action = ComboBox_GetCurSel(GetDlgItem(controls_page,IDC_RIGHTCLICKACTION));
						config_mouse_wheel_action = ComboBox_GetCurSel(GetDlgItem(controls_page,IDC_MOUSEWHEELACTION));
						config_middle_click_action = ComboBox_GetCurSel(GetDlgItem(controls_page,IDC_MIDDLECLICKACTION)) == 1;
						
						if (ComboBox_GetCurSel(GetDlgItem(view_page,IDC_COMBO1)) == 1)
						{
							config_shrink_blit_mode = CONFIG_SHRINK_BLIT_MODE_HALFTONE;
						}
						else
						{
							config_shrink_blit_mode = CONFIG_SHRINK_BLIT_MODE_COLORONCOLOR;
						}
						
						if (old_shrink_blit_mode != config_shrink_blit_mode)
						{
							InvalidateRect(_viv_hwnd,0,FALSE);
						}
						
						old_shrink_blit_mode = config_mag_filter;
						
						if (ComboBox_GetCurSel(GetDlgItem(view_page,IDC_COMBO2)) == 1)
						{
							config_mag_filter = CONFIG_SHRINK_BLIT_MODE_HALFTONE;
						}
						else
						{
							config_mag_filter = CONFIG_SHRINK_BLIT_MODE_COLORONCOLOR;
						}
						
						if (old_shrink_blit_mode != config_mag_filter)
						{
							InvalidateRect(_viv_hwnd,0,FALSE);
						}

						config_auto_zoom = IsDlgButtonChecked(view_page,IDC_AUTO_ZOOM) == BST_CHECKED ? 1 : 0;
						config_auto_zoom_type = ComboBox_GetCurSel(GetDlgItem(view_page,IDC_COMBO4));
						config_loop_animations_once = IsDlgButtonChecked(view_page,IDC_LOOP_ANIMATIONS_ONCE) == BST_CHECKED ? 1 : 0;
						config_preload_next = IsDlgButtonChecked(view_page,IDC_PRELOAD_NEXT_IMAGE) == BST_CHECKED ? 1 : 0;
						config_cache_last = IsDlgButtonChecked(view_page,IDC_CACHE_LAST_IMAGE) == BST_CHECKED ? 1 : 0;
						
						// copy keys.
						_viv_key_list_copy(_viv_key_list,(_viv_key_list_t *)GetWindowLongPtr(GetDlgItem(controls_page,IDC_COMMANDS_LIST),GWLP_USERDATA));
						
						config_language = (SendDlgItemMessageW(general_page,IDC_LANGUAGE,CB_GETCURSEL,0,0) == 1);
						exif_sync(_viv_hwnd,_viv_current_fd->cFileName,1);

						// reinit menu.
						{
							HMENU new_hmenu;
							
							new_hmenu = _viv_create_menu();
							
							if (GetMenu(_viv_hwnd))
							{
								SetMenu(_viv_hwnd,NULL);
							}
							
							if (_viv_hmenu)
							{
								DestroyMenu(_viv_hmenu);
							}
							
							_viv_hmenu = new_hmenu;
							_viv_apply_menu_theme();
							DrawMenuBar(_viv_hwnd);
						}
						

                        // Refresh existing tooltip strings without rebuilding the toolbar.
                        {
                            static const int ids[] = {VIV_ID_NAV_PREV,VIV_ID_NAV_NEXT,VIV_ID_SLIDESHOW_PLAY_ONLY,VIV_ID_SLIDESHOW_PAUSE_ONLY,VIV_ID_VIEW_BESTFIT,VIV_ID_VIEW_1TO1};
                            static const wchar_t *labels[] = {L"Previous Image",L"Next Image",L"Play Slideshow",L"Pause Slideshow",L"Best Fit",L"Actual Size"};
                            unsigned int i;
                            for (i=0;i<sizeof(ids)/sizeof(ids[0]);i++)
                            {
                                TBBUTTONINFOW info;
                                os_zero_memory(&info,sizeof(info));
                                info.cbSize = sizeof(info);
                                info.dwMask = TBIF_TEXT;
                                info.pszText = (LPWSTR)l10n_wide(labels[i]);
                                SendMessageW(_viv_toolbar_hwnd,TB_SETBUTTONINFOW,ids[i],(LPARAM)&info);
                            }
                        }
                        _viv_status_update();
                        InvalidateRect(_viv_hwnd,0,FALSE);

						// do admin commands.
						if (*params)
						{	
							wchar_t exe_filename[STRING_SIZE];
							
							_viv_get_exe_filename(exe_filename);
							
							os_shell_execute(0,exe_filename,1,NULL,params);
						}

						// save settings to disk						
						config_save_settings(config_appdata);
					}
				
					EndDialog(hwnd,0);
					break;
			}

			break;
	}
	
	return FALSE;
}

static void _viv_options(void)
{	
	DialogBox(os_hinstance,MAKEINTRESOURCE(IDD_OPTIONS),_viv_hwnd,_viv_options_proc);
}

// use the default class description, ie: TXT File
static void _viv_install_association_by_extension(const char *association,const char *description,const char *icon_location)
{
	HKEY hkey;
	wchar_t class_name[STRING_SIZE];
	wchar_t key[STRING_SIZE];
	wchar_t default_icon[STRING_SIZE];
	wchar_t dot_association[STRING_SIZE];
	LONG reg_ret;
	
	string_copy_utf8(dot_association,(const utf8_t *)".");
	string_cat_utf8(dot_association,association);
	
	// make sure we uninstall old associations first.
	_viv_uninstall_association_by_extension(association);

	string_copy_utf8(class_name,"fyto");
	string_cat(class_name,dot_association);

	string_copy_utf8(default_icon,"SOFTWARE\\Classes\\fyto");
	string_cat(default_icon,dot_association);
	string_cat_utf8(default_icon,"\\DefaultIcon");

	if (RegCreateKeyExW(HKEY_CURRENT_USER,default_icon,0,0,0,KEY_QUERY_VALUE|KEY_SET_VALUE,0,&hkey,0) == ERROR_SUCCESS)
	{
		if (icon_location)
		{
			wchar_t icon_location_wbuf[STRING_SIZE];
			
			string_copy_utf8(icon_location_wbuf,icon_location);

			_viv_set_registry_string(hkey,0,icon_location_wbuf);
		}
		else
		{
			wchar_t filename[STRING_SIZE];
			wchar_t command[STRING_SIZE];

			_viv_get_exe_filename(filename);
			
			string_copy(command,filename);

			string_cat_utf8(command,(const utf8_t *)",0");
			
			_viv_set_registry_string(hkey,0,command);
		}
			
		RegCloseKey(hkey);
	}	
		
	string_copy_utf8(key,"SOFTWARE\\Classes\\");
	string_cat(key,class_name);
	
	if (RegCreateKeyExW(HKEY_CURRENT_USER,key,0,0,0,KEY_QUERY_VALUE|KEY_SET_VALUE,0,&hkey,0) == ERROR_SUCCESS)
	{
		wchar_t description_wbuf[STRING_SIZE];
		
		string_copy_utf8(description_wbuf,description);
		
		_viv_set_registry_string(hkey,0,description_wbuf);
		
		RegCloseKey(hkey);
	}		
	
	string_copy_utf8(key,"SOFTWARE\\Classes\\");
	string_cat(key,class_name);
	string_cat_utf8(key,"\\shell\\open\\command");
	
	if (RegCreateKeyExW(HKEY_CURRENT_USER,key,0,0,0,KEY_QUERY_VALUE|KEY_SET_VALUE,0,&hkey,0) == ERROR_SUCCESS)
	{
		wchar_t filename[STRING_SIZE];
		wchar_t command[STRING_SIZE];

		_viv_get_exe_filename(filename);
		
		string_copy_utf8(command,(const utf8_t *)"\"");
		string_cat(command,filename);
		string_cat_utf8(command,(const utf8_t *)"\" \"%1\"");
		
		_viv_set_registry_string(hkey,0,command);
		
		RegCloseKey(hkey);
	}

	string_copy_utf8(key,"SOFTWARE\\Classes\\");
	string_cat(key,dot_association);
	
	reg_ret = RegCreateKeyExW(HKEY_CURRENT_USER,key,0,0,0,KEY_QUERY_VALUE|KEY_SET_VALUE,0,&hkey,0);
	if (reg_ret == ERROR_SUCCESS)
	{
		wchar_t wbuf[STRING_SIZE];
		
		if (!_viv_get_registry_string(hkey,(const utf8_t *)"fyto.Backup",wbuf,STRING_SIZE))
		{
			if (!_viv_get_registry_string(hkey,0,wbuf,STRING_SIZE))
			{
				*wbuf = 0;
			}
			
			_viv_set_registry_string(hkey,(const utf8_t *)"fyto.Backup",wbuf);
		}

		_viv_set_registry_string(hkey,0,class_name);
		
		RegCloseKey(hkey);
	}
	else
	{
		debug_printf("RegCreateKeyExW failed %u\n",reg_ret);
	}
}

static void _viv_uninstall_association_by_extension(const char *association)
{
	long reg_ret;
	HKEY hkey;
	wchar_t key[STRING_SIZE];
	
	string_copy_utf8(key,(const utf8_t *)"SOFTWARE\\Classes\\.");
	string_cat_utf8(key,association);
	
	// debug_printf("query %S\n",key);
	
	if (RegCreateKeyExW(HKEY_CURRENT_USER,key,0,0,0,KEY_QUERY_VALUE|KEY_SET_VALUE,0,&hkey,0) == ERROR_SUCCESS)
	{
		wchar_t wbuf[STRING_SIZE];
		
		if (_viv_get_registry_string(hkey,(const utf8_t *)"fyto.Backup",wbuf,STRING_SIZE))
		{
			_viv_set_registry_string(hkey,0,wbuf);

			// debug_printf("Delete fyto.Backup\n");

			reg_ret = RegDeleteValueA(hkey,"fyto.Backup");
			if (reg_ret == ERROR_SUCCESS)
			{
				// debug_printf("Delete fyto.Backup OK\n");
			}
			else
			{
				debug_printf("RegDeleteValueA failed %u\n",reg_ret);
			}
		}

		RegCloseKey(hkey);
	}
	
	string_copy_utf8(key,(const utf8_t *)"SOFTWARE\\Classes\\fyto.");
	string_cat_utf8(key,association);
	
	RegDeleteKey(HKEY_CURRENT_USER,key);
}

static int _viv_is_association(const char *association)
{
	int ret;
	HKEY hkey;
	wchar_t class_name[STRING_SIZE];
	wchar_t key[STRING_SIZE];
	
	string_copy_utf8(class_name,(const utf8_t *)"fyto.");
	string_cat_utf8(class_name,association);
	
	ret = 0;

	string_copy_utf8(key,"SOFTWARE\\Classes\\.");
	string_cat_utf8(key,association);
	
//debug_printf("key %S\n",key);
	
	if (RegOpenKeyExW(HKEY_CURRENT_USER,key,0,KEY_QUERY_VALUE,&hkey) == ERROR_SUCCESS)
	{
		wchar_t wbuf[STRING_SIZE];

//debug_printf("key OK\n",key);

		if (_viv_get_registry_string(hkey,0,wbuf,STRING_SIZE))
		{
//debug_printf("value cmp %S %S\n",wbuf,class_name);
			if (string_compare(wbuf,class_name) == 0)
			{
				ret++;
			}
		}

		RegCloseKey(hkey);
	}

	string_copy_utf8(key,"SOFTWARE\\Classes\\");
	string_cat(key,class_name);
	string_cat_utf8(key,(const utf8_t *)"\\shell\\open\\command");
	
//debug_printf("key %S\n",key);
	
	if (RegOpenKeyExW(HKEY_CURRENT_USER,key,0,KEY_QUERY_VALUE,&hkey) == ERROR_SUCCESS)
	{
		wchar_t wbuf[STRING_SIZE];

		if (_viv_get_registry_string(hkey,0,wbuf,STRING_SIZE))
		{
			wchar_t filename[STRING_SIZE];
			wchar_t command[STRING_SIZE];

//debug_printf("key OK\n",key);

			_viv_get_exe_filename(filename);
			
			string_copy_utf8(command,(const utf8_t *)"\"");
			string_cat(command,filename);
			string_cat_utf8(command,(const utf8_t *)"\" \"%1\"");

//debug_printf("value cmp %S %S\n",wbuf,command);
			
			if (string_compare(wbuf,command) == 0)
			{
				ret++;
			}
		}

		RegCloseKey(hkey);
	}

	return ret == 2;
}

static int _viv_get_registry_string(HKEY hkey,const utf8_t *value,wchar_t *wbuf,int size_in_wchars)
{
	wchar_t value_wbuf[STRING_SIZE];
	wchar_t *value_wp;
	DWORD cbData;
	DWORD type;
	
	if (value)
	{
		string_copy_utf8(value_wbuf,value);
		value_wp = value_wbuf;
	}
	else
	{
		value_wp = 0;
	}
	
	cbData = size_in_wchars * sizeof(wchar_t);
	
	if (RegQueryValueExW(hkey,value_wp,0,&type,(BYTE *)wbuf,&cbData) == ERROR_SUCCESS)
	{
		if ((type == REG_SZ) || (type == REG_EXPAND_SZ))
		{
			return 1;
		}
	}
	
	return 0;
}

static int _viv_set_registry_string(HKEY hkey,const utf8_t *value,const wchar_t *wbuf)
{
	wchar_t value_wbuf[STRING_SIZE];
	wchar_t *value_wp;
	LONG reg_ret;

	if (value)
	{
		string_copy_utf8(value_wbuf,value);
		value_wp = value_wbuf;
	}
	else
	{
		value_wp = 0;
	}	

	reg_ret = RegSetValueExW(hkey,value_wp,0,REG_SZ,(BYTE *)wbuf,(string_length(wbuf) + 1) * sizeof(wchar_t));
	if (reg_ret == ERROR_SUCCESS)
	{
		return 1;
	}
	else
	{
		debug_printf("failed to set reg value %u %s %S",reg_ret,value,wbuf);
	}
	
	return 0;
}

VOID NTAPI _viv_timer_queue_timer_callback(PVOID param,BOOLEAN TimerOrWaitFired)
{
	if (!_viv_is_animation_timer_event)
	{
		_viv_is_animation_timer_event = 1;
		
		PostMessage(_viv_hwnd,WM_TIMER,VIV_ID_ANIMATION_TIMER,0);
	}
}

static void _viv_timer_start(void)
{
	if (!_viv_is_animation_timer)
	{
		_viv_is_animation_timer = 1;
		
		_viv_animation_timer_tick_start = os_get_tick_count();
		_viv_timer_tick = 0;
		
		if ((os_CreateTimerQueueTimer) && (os_DeleteTimerQueueTimer))
		{
			_viv_is_timer_queue_timer = 0;
			
			if (os_CreateTimerQueueTimer(&_viv_timer_queue_timer_handle,NULL,_viv_timer_queue_timer_callback,NULL,1,1,0))
			{
				_viv_is_timer_queue_timer = 1;
			}
		}
		else
		{
			SetTimer(_viv_hwnd,VIV_ID_ANIMATION_TIMER,USER_TIMER_MINIMUM,0);
		}
		
		_viv_update_prevent_sleep();
	}
}

static void _viv_mousemove(void)
{
	POINT pt;
	
	GetCursorPos(&pt);
	
//	debug_printf("MOUSEMOVE %d %d, last %d %d\n",pt.x,pt.y,_viv_mousemove_x,_viv_mousemove_y);
	
	if ((pt.x != _viv_mousemove_x) || (pt.y != _viv_mousemove_y))
	{
		_viv_show_cursor();
		
		if (!_viv_should_show_cursor())
		{
			_viv_start_hide_cursor_timer();
		}		
	}
	
	_viv_mousemove_x = pt.x;
	_viv_mousemove_y = pt.y;
}

static void _viv_update_src_pixel(int force,int update_statusbar)
{
//	if ((config_pixel_info) || ((_viv_is_alt) && (_viv_is_tracking_mouse)))
	if (config_pixel_info)
	{
		POINT src_pixel_pt;
		POINT client_pt;
		RECT client_rect;
		POINT pt;
		
		GetCursorPos(&pt);
		
		client_pt.x = pt.x;
		client_pt.y = pt.y;
		ScreenToClient(_viv_hwnd,&client_pt);
		_viv_viewport_rect(&client_rect);
		
		if (_viv_get_src_pixel_pos(client_pt.x,client_pt.y,&src_pixel_pt))
		{
			
		}
		else
		{
			src_pixel_pt.x = -1;
			src_pixel_pt.y = -1;
		}

		if ((force) || (src_pixel_pt.x != _viv_src_pixel_x) || (src_pixel_pt.y != _viv_src_pixel_y))
		{
			COLORREF src_pixel_rgb;
			
			_viv_src_pixel_x = src_pixel_pt.x;
			_viv_src_pixel_y = src_pixel_pt.y;
			
			if ((_viv_src_pixel_x >= 0) && (_viv_src_pixel_y >= 0))
			{
				_viv_get_src_pixel_rgb(_viv_src_pixel_x,_viv_src_pixel_y,&src_pixel_rgb);
			}
			
			_viv_src_pixel_r = GetRValue(src_pixel_rgb);
			_viv_src_pixel_g = GetGValue(src_pixel_rgb);
			_viv_src_pixel_b = GetBValue(src_pixel_rgb);

			if (update_statusbar)
			{
				_viv_status_update();
			}
			
/*
			if ((src_pixel_pt.x != -1) && (src_pixel_pt.y != -1))
			{
				_viv_tooltip_update();
			}
			else
			{
				_viv_tooltip_hide();
			}*/
		}
	}
	else
	{
		_viv_src_pixel_x = -1;
		_viv_src_pixel_y = -1;
	}

/*	
	if ((_viv_is_alt) && (_viv_is_tracking_mouse))
	{
		_viv_tooltip_update_track_position();
	}
	else
	{
		_viv_tooltip_hide();
	}
	*/
}

static void _viv_animation_pause(void)
{
	_viv_animation_play = !_viv_animation_play;
}

static void _viv_frame_step(void)
{
	_viv_frame_looped = 0;
	
	if (_viv_animation_play)
	{
		_viv_animation_play = 0;
	}

	if (_viv_frame_count > 1)			
	{
		if ((_viv_frame_loaded_count == _viv_frame_count) || (_viv_frame_position + 1 < _viv_frame_loaded_count))
		{
			_viv_frame_position++;
			if (_viv_frame_position == _viv_frame_count)
			{
				_viv_frame_position = 0;
			}

			_viv_animation_timer_tick_start = os_get_tick_count();
			_viv_timer_tick = 0;
		
			_viv_update_src_pixel(1,0);
			_viv_status_update();
			
			InvalidateRect(_viv_hwnd,NULL,FALSE);
			UpdateWindow(_viv_hwnd);
		}
	}
}

static void _viv_frame_prev(void)
{
	_viv_frame_looped = 0;

	if (_viv_animation_play)
	{
		_viv_animation_play = 0;
	}

	if (_viv_frame_count > 1)
	{
		if (_viv_frame_position > 0)
		{
			_viv_frame_position--;
		}
		else
		{
			_viv_frame_position = _viv_frame_loaded_count - 1;
		}
	
		_viv_animation_timer_tick_start = os_get_tick_count();
		_viv_timer_tick = 0;
		
		_viv_update_src_pixel(1,0);
		_viv_status_update();
		
		InvalidateRect(_viv_hwnd,NULL,FALSE);
		UpdateWindow(_viv_hwnd);
	}
}

static void _viv_toggle_fit_100(void)
{
    _viv_request_full_detail(0);
 int rw,rh;
 if (!_viv_image_wide || !_viv_image_high) return;
 _viv_get_render_size(&rw,&rh);
 if (rw == _viv_image_wide && rh == _viv_image_high)
 {
  _viv_1to1 = 0;
  _viv_explicit_fit = 1;
 }
 else
 {
  _viv_explicit_fit = 0;
  _viv_1to1 = 1;
  _viv_request_full_resolution();
 }
 _viv_zoom_pos = 0;
 _viv_have_old_zoom = 0;
 _viv_view_set(0,0,1);
 _viv_status_update();
 _viv_toolbar_update_buttons();
 InvalidateRect(_viv_hwnd,0,FALSE);
}

static void _viv_view_1to1(void)
{
 _viv_explicit_fit = 0;
	if (_viv_1to1)	
	{
		if (_viv_have_old_zoom)
		{
			_viv_1to1 = 0;
			_viv_zoom_pos = _viv_old_zoom_pos;
			_viv_view_set(_viv_view_x,_viv_view_y,1);
			InvalidateRect(_viv_hwnd,0,FALSE);
			
			return;
		}
	}
	
	_viv_have_old_zoom = 1;
	_viv_old_zoom_pos = _viv_zoom_pos;
	
	_viv_1to1 = 1;
	_viv_request_full_resolution();
	_viv_zoom_pos = 0;
	_viv_view_set(_viv_view_x,_viv_view_y,1);
	InvalidateRect(_viv_hwnd,0,FALSE);
}

static void _viv_playlist_add_current_if_empty(void)
{	
	// add current?
	if (!_viv_playlist_start)
	{
		if (*_viv_current_fd->cFileName)
		{
			_viv_playlist_add(_viv_current_fd);
		}
	}
}

static void _viv_playlist_clearall(void)
{	
	_viv_playlist_t *d;
	
	d = _viv_playlist_start;
	while(d)
	{
		_viv_playlist_t *next_d;
		
		next_d = d->next;
		
		mem_free(d);
		
		d = next_d;
	}
	
	if (_viv_playlist_shuffle_indexes)
	{
		mem_free(_viv_playlist_shuffle_indexes);

		_viv_playlist_shuffle_indexes = 0;
		_viv_playlist_shuffle_allocated = 0;
	}
	
	_viv_playlist_start = 0;
	_viv_playlist_last = 0;
	_viv_playlist_count = 0;
	_viv_playlist_id.QuadPart = 0;
}

static void _viv_playlist_delete(const WIN32_FIND_DATA *fd)
{
	if (_viv_playlist_shuffle_indexes)
	{
		int index;
		
		index = _viv_playlist_shuffle_index_from_fd(fd);
		if (index != -1)
		{
			_viv_playlist_t *d;
	
			d = _viv_playlist_shuffle_indexes[index];
			
			os_move_memory(_viv_playlist_shuffle_indexes + index,_viv_playlist_shuffle_indexes + index + 1,_viv_playlist_count - (index + 1));
			
			if (_viv_playlist_start == d)
			{
				_viv_playlist_start = d->next;
			}
			else
			{
				d->prev->next = d->next;
			}
		
			if (_viv_playlist_last == d)
			{
				_viv_playlist_last = d->prev;
			}
			else
			{
				d->next->prev = d->prev;
			}
		
			mem_free(d);

			_viv_playlist_count--;		
		}
	}
	else
	{
		_viv_playlist_t *d;
	
		d = _viv_playlist_from_fd(fd);
		if (d)
		{
			if (_viv_playlist_start == d)
			{
				_viv_playlist_start = d->next;
			}
			else
			{
				d->prev->next = d->next;
			}
		
			if (_viv_playlist_last == d)
			{
				_viv_playlist_last = d->prev;
			}
			else
			{
				d->next->prev = d->prev;
			}
		
			mem_free(d);

			_viv_playlist_count--;
		}
	}
}

static void _viv_playlist_rename(const wchar_t *old_filename,const wchar_t *new_filename)
{
	_viv_playlist_t *d;
	
	d = _viv_playlist_start;
	while(d)
	{
		if (string_compare(d->fd.cFileName,old_filename) == 0)
		{
			string_copy(d->fd.cFileName,new_filename);
		
			break;
		}
		
		d = d->next;
	}
}

static _viv_playlist_t *_viv_playlist_add(const WIN32_FIND_DATA *fd)
{
	_viv_playlist_t *d;
	
	d = (_viv_playlist_t *)mem_alloc(sizeof(_viv_playlist_t));
	
	os_copy_memory(&d->fd,fd,sizeof(WIN32_FIND_DATA));
	d->fd.dwReserved0 = _viv_playlist_id.HighPart;
	d->fd.dwReserved1 = _viv_playlist_id.LowPart;
	_viv_playlist_id.QuadPart = _viv_playlist_id.QuadPart + 1;
	
	if (_viv_playlist_start)
	{
		_viv_playlist_last->next = d;
		d->prev = _viv_playlist_last;
	}
	else
	{
		_viv_playlist_start = d;
		d->prev = 0;
	}
	
	_viv_playlist_last = d;
	d->next = 0;
	
	if (_viv_playlist_shuffle_indexes)
	{
		// make sure shuffle list has enough room...
		if (_viv_playlist_count + 1 > _viv_playlist_shuffle_allocated)
		{
			_viv_playlist_t **new_indexes;
			
			_viv_playlist_shuffle_allocated	*= 2;
			
			if (!_viv_playlist_shuffle_allocated)
			{
				_viv_playlist_shuffle_allocated = _VIV_DEFAULT_SHUFFLE_ALLOCATED;
			}
			
			new_indexes = mem_alloc(_viv_playlist_shuffle_allocated * sizeof(_viv_playlist_t *));
			
			os_copy_memory(new_indexes,_viv_playlist_shuffle_indexes,_viv_playlist_count * sizeof(_viv_playlist_t *));
			
			mem_free(_viv_playlist_shuffle_indexes);
			
			_viv_playlist_shuffle_indexes = new_indexes;
		}
		
		// place in shuffle list in a random position.
		{
			int index;
			
			index = ((rand() * RAND_MAX) + rand()) % (_viv_playlist_count + 1);

			if (_viv_playlist_count != index)
			{
				_viv_playlist_shuffle_indexes[_viv_playlist_count] = _viv_playlist_shuffle_indexes[index];
			}
			
			_viv_playlist_shuffle_indexes[index] = d;
		}
	}
	
	_viv_playlist_count++;
	
	return d;
}

static void _viv_playlist_add_path(const wchar_t *full_path_and_filename)
{
	WIN32_FIND_DATA fd;
	wchar_t buf[STRING_SIZE];
	HANDLE h;

	string_copy(buf,full_path_and_filename);
	string_cat_utf8(buf,(const utf8_t *)"\\*.*");

	h = FindFirstFile(buf,&fd);
	if (h != INVALID_HANDLE_VALUE)
	{
		for(;;)
		{
			if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
			{
				if (!((string_compare_ascii(fd.cFileName,".") == 0) || (string_compare_ascii(fd.cFileName,"..") == 0)))
				{
					string_copy(buf,full_path_and_filename);
					string_cat_path_separator(buf);
					string_cat(buf,fd.cFileName);
					
					_viv_playlist_add_path(buf);
				}
			}
			else
			{
				if (_viv_is_valid_filename(&fd))
				{
					string_copy(buf,full_path_and_filename);
					string_cat_path_separator(buf);
					string_cat(buf,fd.cFileName);
					
					string_copy(fd.cFileName,buf);
					
					_viv_playlist_add(&fd);
				}
			}

			if (!FindNextFile(h,&fd)) break;
		}
		
		FindClose(h);
	}
}

static void _viv_playlist_add_filename(const wchar_t *filename)
{
	WIN32_FIND_DATA fd;
	wchar_t full_path_and_filename[STRING_SIZE];
	wchar_t cwd[STRING_SIZE];
	
	GetCurrentDirectory(STRING_SIZE,cwd);

	string_path_combine(full_path_and_filename,cwd,filename);
	
	if ((os_GetFileAttributesExW) && (os_GetFileAttributesExW(full_path_and_filename,GetFileExInfoStandard,&fd)))
	{
		if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
		{
			_viv_playlist_add_path(full_path_and_filename);
		}
		else
		{
			string_copy(fd.cFileName,full_path_and_filename);

			if (_viv_is_valid_filename(&fd))
			{
				_viv_playlist_add(&fd);
			}
		}
	}
}

static void _viv_timer_stop(void)
{
	if (_viv_is_animation_timer)
	{
		_viv_is_animation_timer = 0;
		
		if ((os_CreateTimerQueueTimer) && (os_DeleteTimerQueueTimer))
		{
			if (_viv_is_timer_queue_timer)
			{
				os_DeleteTimerQueueTimer(NULL,_viv_timer_queue_timer_handle,NULL);
				
				_viv_is_timer_queue_timer = 0;
			}
		}
		else
		{
			KillTimer(_viv_hwnd,VIV_ID_ANIMATION_TIMER);
		}

		_viv_update_prevent_sleep();
	}
}

static int _viv_is_window_maximized(HWND hwnd)
{
	// are we minimized with the WPF_RESTORETOMAXIMIZED flag set?
	if (IsIconic(hwnd))
	{
		WINDOWPLACEMENT wp;

		// IsZoomed does not work when the window is minimized.
		// its ok to use GetWindowPlacement here as we do not touch the normal rect.
		wp.length = sizeof(WINDOWPLACEMENT);
		GetWindowPlacement(hwnd,&wp);

		if (wp.flags & WPF_RESTORETOMAXIMIZED)
		{
			return 1;
		}
	}

	if (IsZoomed(hwnd))
	{
		return 1;
	}

	return 0;
}

static INT_PTR CALLBACK _viv_custom_rate_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	if (msg == WM_INITDIALOG) { l10n_dialog(hwnd); }

	switch(msg)
	{
		case WM_INITDIALOG:
		{
			os_center_dialog(hwnd);

			SetDlgItemInt(hwnd,IDC_CUSTOM_RATE_EDIT,config_slideshow_custom_rate,FALSE);

			os_ComboBox_AddString(hwnd,IDC_CUSTOM_RATE_TYPE_COMBO,(const utf8_t *)l10n_text("milliseconds"));
			os_ComboBox_AddString(hwnd,IDC_CUSTOM_RATE_TYPE_COMBO,(const utf8_t *)l10n_text("seconds"));
			os_ComboBox_AddString(hwnd,IDC_CUSTOM_RATE_TYPE_COMBO,(const utf8_t *)l10n_text("minutes"));
			
			ComboBox_SetCurSel(GetDlgItem(hwnd,IDC_CUSTOM_RATE_TYPE_COMBO),config_slideshow_custom_rate_type);

			return TRUE;
		}
		
		case WM_COMMAND:
		
			switch(LOWORD(wParam))
			{
				case IDOK:
					config_slideshow_custom_rate_type = ComboBox_GetCurSel(GetDlgItem(hwnd,IDC_CUSTOM_RATE_TYPE_COMBO));
					config_slideshow_custom_rate = GetDlgItemInt(hwnd,IDC_CUSTOM_RATE_EDIT,NULL,FALSE);
					EndDialog(hwnd,1);
					break;

				case IDCANCEL:
					EndDialog(hwnd,0);
					break;
			}

			break;
	}
	
	return FALSE;
}

#include "fyto_about.h"

static void _viv_update_frame(const RECT *target)
{
    const UINT flags=SWP_FRAMECHANGED|SWP_NOZORDER|SWP_NOACTIVATE|SWP_DEFERERASE;

    _viv_changing_frame=1;
    if (target && _viv_is_fullscreen)
    {
        // Leave fullscreen directly at the fitted rectangle.
        _viv_fullscreen_is_maxed=0;
        _viv_fullscreen_rect=*target;
        _viv_toggle_fullscreen();
    }
    else
    {
        BOOL restored=FALSE;
        if (!_viv_is_fullscreen)
        {
            DWORD style=GetWindowLong(_viv_hwnd,GWL_STYLE);
            DWORD chrome=WS_CAPTION|WS_SYSMENU|WS_MAXIMIZEBOX|WS_MINIMIZEBOX|(config_show_thickframe?WS_THICKFRAME:0);
            if ((style & chrome)!=chrome)SetWindowLong(_viv_hwnd,GWL_STYLE,style|chrome);
        }
        if (GetMenu(_viv_hwnd))SetMenu(_viv_hwnd,NULL);
        _viv_status_show(_viv_is_fullscreen ? 0 : config_show_status);
        _viv_controls_show(config_show_controls);

        if (target && IsZoomed(_viv_hwnd))
        {
            WINDOWPLACEMENT placement={sizeof(placement)};
            // The viewer is a tool window, so its normal placement uses screen coordinates.
            if (GetWindowPlacement(_viv_hwnd,&placement))
            {
                placement.flags=0;
                placement.showCmd=SW_SHOWNORMAL;
                placement.rcNormalPosition=*target;
                restored=SetWindowPlacement(_viv_hwnd,&placement);
            }
            if (!restored)ShowWindow(_viv_hwnd,SW_RESTORE);
        }
        if (target && !restored)
            SetWindowPos(_viv_hwnd,NULL,target->left,target->top,target->right-target->left,target->bottom-target->top,flags);
        else if (!target)
            SetWindowPos(_viv_hwnd,NULL,0,0,0,0,flags|SWP_NOMOVE|SWP_NOSIZE);
    }
    _viv_changing_frame=0;
    _viv_on_size();
    RedrawWindow(_viv_hwnd,NULL,NULL,RDW_FRAME|RDW_INVALIDATE|RDW_ERASE|RDW_ALLCHILDREN|RDW_UPDATENOW);
}

static void _viv_update_ontop(void)
{
	int is_top_most;
	static BYTE displayed_pin;
	
	is_top_most = 0;
	
	switch(config_ontop)
	{
		case 1:
			is_top_most = 1;
			break;
			
		case 2:
			is_top_most = (_viv_is_slideshow) || ((_viv_frame_count > 1) && (_viv_animation_play));
			break;
	}

	SetWindowPos(_viv_hwnd,is_top_most ? HWND_TOPMOST : HWND_NOTOPMOST,0,0,0,0,SWP_NOSIZE|SWP_NOMOVE|SWP_NOACTIVATE);
    if (displayed_pin!=(config_ontop==1))
    {
        displayed_pin=config_ontop==1;
        /* The pin is drawn in the non-client area; the client image does not
           change, so repaint only the frame. */
        RedrawWindow(_viv_hwnd,NULL,NULL,RDW_FRAME);
    }
}

static void _viv_update_prevent_sleep(void)
{
	BYTE _is_prevent_sleep;
	
	_is_prevent_sleep = 0;
	
	if (config_prevent_sleep)
	{
		if ((_viv_is_slideshow) || (_viv_is_animation_timer))
		{
			_is_prevent_sleep = 1;
		}
	}
	
	// _is_prevent_sleep changed?
	if (!!_viv_is_prevent_sleep != !!_is_prevent_sleep)
	{
		if (_os_SetThreadExecutionState)
		{	
			_os_SetThreadExecutionState(_is_prevent_sleep ? (ES_CONTINUOUS | ES_DISPLAY_REQUIRED | ES_SYSTEM_REQUIRED) : ES_CONTINUOUS);
		}
		
		_viv_is_prevent_sleep = _is_prevent_sleep;
	}
}

static void _viv_dst_pos_set(int x,int y)
{
	if (x < 0)
	{
		x = 0;
	}

	if (y < 0)
	{
		y = 0;
	}

	if (x > 1000)
	{
		x = 1000;
	}

	if (y > 1000)
	{
		y = 1000;
	}

	if ((x != _viv_dst_pos_x) || (y != _viv_dst_pos_y))
	{
		_viv_dst_pos_x = x;
		_viv_dst_pos_y = y;
		
		InvalidateRect(_viv_hwnd,NULL,FALSE);
	}

	_viv_status_update_temp_pos_zoom();	
}

static void _viv_dst_zoom_set(int x,int y)
{
	if (x < 0)
	{
		x = 0;
	}
	else
	if (x > _VIV_DST_ZOOM_MAX - 1)
	{
		x = _VIV_DST_ZOOM_MAX - 1;
	}
	
	if (y < 0)
	{
		y = 0;
	}
	else
	if (y > _VIV_DST_ZOOM_MAX - 1)
	{
		y = _VIV_DST_ZOOM_MAX - 1;
	}
	
	if ((x != _viv_dst_zoom_x_pos) || (y != _viv_dst_zoom_y_pos))
	{
		_viv_dst_zoom_x_pos = x;
		_viv_dst_zoom_y_pos = y;
		
		InvalidateRect(_viv_hwnd,NULL,FALSE);
	}

	_viv_status_update_temp_pos_zoom();	
	/*
	{
		RECT rect;
		int wide;
		int high;
		int rw;
		int rh;
		double new_view_x;
		double new_view_y;

		
		_viv_viewport_rect(&rect);
		wide = rect.right - rect.left;
		high = rect.bottom - rect.top;	
		_viv_get_render_size(&rw,&rh);
	
		new_view_x = (int)(((_viv_view_ix * rw) / _viv_image_wide) + 0.5) + (((_viv_dst_pos_x - 250) * (wide*2)) / 1000) - (wide / 2) - (rw / 2);
		new_view_y = (int)(((_viv_view_iy * rh) / _viv_image_high) + 0.5) + (((_viv_dst_pos_y - 250) * (high*2)) / 1000) - (high / 2) - (rh / 2);

debug_printf("RESTORE VIEW x %d y %d ix %d iy %d rw %d rh %d wide %d high %d\n",(int)(new_view_x),(int)(new_view_y),(int)_viv_view_ix,(int)_viv_view_iy,rw,rh,wide,high)		;
//		_viv_view_set((int)(_viv_view_ix * (double)rw),(int)(_viv_view_iy * (double)rh),1);
		_viv_view_set((int)new_view_x,(int)new_view_y,1);
	}
	*/
}

static void _viv_frame_skip(int size)
{
	if (_viv_frame_count > 1)			
	{
		if (size > 0)
		{
			while(size > 0)
			{
				if ((_viv_frame_loaded_count == _viv_frame_count) || (_viv_frame_position + 1 < _viv_frame_loaded_count))
				{
					_viv_frame_position++;
					if (_viv_frame_position == _viv_frame_count)
					{
						_viv_frame_position = 0;
					}

					_viv_animation_timer_tick_start = os_get_tick_count();
					_viv_timer_tick = 0;
				}

				/* A 0 ms frame must still consume the jump. When the loop cannot
				   advance (frames still loading, position == last loaded) `size`
				   would otherwise never change and the UI thread would spin here
				   forever; the animation timer clamps the same value to 1 ms. */
				{
					DWORD delay = _viv_frames[_viv_frame_position].delay;
					if (!delay) delay = 1;
					size -= (int)delay;
				}
			}
		}
		else
		if (size < 0)
		{
			while(size < 0)
			{
				_viv_frame_position--;
				if (_viv_frame_position < 0)
				{
					_viv_frame_position = _viv_frame_loaded_count - 1;
				}
				
				_viv_animation_timer_tick_start = os_get_tick_count();
				_viv_timer_tick = 0;
				
				{
					DWORD delay = _viv_frames[_viv_frame_position].delay;
					if (!delay) delay = 1;
					size += (int)delay;
				}
			}
		}
			
		_viv_update_src_pixel(1,0);
		_viv_status_update();
		
		InvalidateRect(_viv_hwnd,NULL,FALSE);
		UpdateWindow(_viv_hwnd);
	}
}

static int _viv_webp_info_proc(_viv_webp_t *viv_webp,DWORD frame_count,DWORD wide,DWORD high,int has_alpha)
{
	int ret;
	
	ret = 0;
	
	viv_webp->wide = wide;
	viv_webp->high = high;
	viv_webp->has_alpha = has_alpha;
	viv_webp->frame_count = frame_count;
    if (_viv_loading_in_background(viv_webp->job) && !_viv_cache_image_fits(wide, high, frame_count))
    {
        viv_webp->job->preview_only = TRUE;
        return 0;
    }

	viv_webp->screen_hdc = GetDC(NULL);
	if (viv_webp->screen_hdc)
	{
		viv_webp->mem_hdc = CreateCompatibleDC(viv_webp->screen_hdc);
		
		if (viv_webp->mem_hdc)
		{
			ret = 1;
		}
	}
	
	return ret;
}

static int _viv_webp_frame_proc(_viv_webp_t *viv_webp,BYTE *pixels,int delay)
{
    _viv_load_job_t *job = viv_webp->job;
	// always load first frame..
	if ((viv_webp->frame_index) && (_viv_load_stop_state(job)))
	{
		return 0;
	}
	
	if (viv_webp->has_alpha)
	{
		BYTE *p;
		DWORD run;
		
		run = viv_webp->wide * viv_webp->high;
		p = pixels;
		
		while(run)
		{
			int a;

			a = p[3];
			
			if (a != 255)
			{
				while(run)
				{
					int r;
					int g;
					int b;
					int a;

					r = p[0];
					g = p[1];
					b = p[2];
					a = p[3];
					
					b = config_windowed_background_color_b + ((b - config_windowed_background_color_b) * a) / 255;
					g = config_windowed_background_color_g + ((g - config_windowed_background_color_g) * a) / 255;
					r = config_windowed_background_color_r + ((r - config_windowed_background_color_r) * a) / 255;
					
					p[0] = r;
					p[1] = g;
					p[2] = b;
					p[3] = 255;
					
					p += 4;
					run--;
				}
				
				break;
			}
			
			p += 4;
			run--;
		}
	}
	
	/*
	{
		int x;
		int y;
		
		for(y=0;y<height;y++)
		{
			for(x=0;x<width;x++)
			{
				SetPixel(screen_hdc,x,y,RGB(pixels[(x + (y * width)) * 4],pixels[(x + (y * width)) * 4],pixels[(x + (y * width)) * 4]));
			}
		}
	}
	*/

	// RGBA => BGR
	
	{
		const BYTE *p;
		BYTE *d;
		DWORD high_run;
		
		high_run = viv_webp->high;
		p = pixels;
		d = pixels;

		while(high_run)
		{
			BYTE *wd;
			DWORD wide_run;
			
			wide_run = viv_webp->wide;
			wd = d;
		
			while(wide_run)
			{
				int a;
				int r;
				int g;
				int b;
				
				r = p[0];
				g = p[1];
				b = p[2];
				a = p[3];
				
				p += 4;
				
				wd[0] = b;
				wd[1] = g;
				wd[2] = r;
				wd += 3;
				
				wide_run--;
			}
			
			d += (((viv_webp->wide * 3) + 3) / 4) * 4;
			
			high_run--;
		}
	}
	

	{
		BITMAPINFO bmi;
		HBITMAP hbitmap;

		// Create compatible bitmap
		ZeroMemory(&bmi, sizeof(BITMAPINFO));
		bmi.bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
		bmi.bmiHeader.biWidth = viv_webp->wide;
		bmi.bmiHeader.biHeight = -(int)viv_webp->high; // Negative height to indicate top-down bitmap
		bmi.bmiHeader.biPlanes = 1;
		bmi.bmiHeader.biBitCount = 24;
		bmi.bmiHeader.biCompression = BI_RGB;
		
		hbitmap = CreateCompatibleBitmap(viv_webp->screen_hdc,viv_webp->wide,viv_webp->high);

		// Set RGB data to the bitmap
		if (hbitmap) 
		{
			int mip_wide;
			int mip_high;

			SetDIBits(viv_webp->mem_hdc,hbitmap,0,viv_webp->high,pixels,&bmi,DIB_RGB_COLORS);

			if (viv_webp->orientation > 1)
			{
				HBITMAP new_hbitmap;
				
				new_hbitmap = _viv_orientate_hbitmap(hbitmap,viv_webp->orientation);
				if (new_hbitmap)
				{
					DeleteObject(hbitmap);
					hbitmap = new_hbitmap;
				}
			}
			
			if (viv_webp->frame_index == 0)
			{
				_viv_reply_load_image_first_frame_t first_frame;

				first_frame.wide = viv_webp->wide;
				first_frame.high = viv_webp->high;
				first_frame.frame.hbitmap = hbitmap;
				first_frame.frame.top_down = FALSE;
				first_frame.frame.mipmap = NULL;
				first_frame.frame.delay = 0;
				first_frame.frame_count = viv_webp->frame_count;
				
				if (viv_webp->frame_count > 1)
				{
					/* Zero-length frames are legal in the container. Keep every
					   consumer away from a 0 ms delay: the timer would clamp it
					   to 1 ms, and a 0 in the jump loop's delay accounting can
					   make _viv_frame_skip spin. */
					first_frame.frame.delay = delay > 0 ? (DWORD)delay : 1;
				}

				// preload first mipmap
				_viv_get_mipmap(hbitmap,first_frame.wide,first_frame.high,job->render_wide/2,job->render_high/2,&mip_wide,&mip_high,&first_frame.frame.mipmap, FALSE);

				_viv_reply_add(job, _VIV_REPLY_LOAD_IMAGE_FIRST_FRAME,sizeof(_viv_reply_load_image_first_frame_t),&first_frame);
			}
			else
			{
				_viv_frame_t frame = {0};
				
				frame.hbitmap = hbitmap;
				frame.mipmap = NULL;
				frame.delay = delay > 0 ? (DWORD)delay : 1;
				
//printf("DELAY %d\n",delay)				;

				_viv_get_mipmap(hbitmap,viv_webp->wide,viv_webp->high,job->render_wide/2,job->render_high/2,&mip_wide,&mip_high,&frame.mipmap, FALSE);
				
				_viv_reply_add(job, _VIV_REPLY_LOAD_IMAGE_ADDITIONAL_FRAME,sizeof(_viv_frame_t),&frame);
			}
			
			viv_webp->frame_index++;
		}
	}
	
	return 1;
}

// 14.447 - CreateStreamOnHGlobal - this is too slow over slow networks -which doesn't matter because the gif wont show the first frame until the entire gif is loaded anyway.
// 14.520 - CreateStreamOnHGlobal
// 15.834 - SHCreateStreamOnFile
// 15.850 - SHCreateStreamOnFile
// 14.914 - _viv stream - 1MB file buffer
// 14.914 - _viv stream
static BOOL _viv_reply_reduced_bitmap(_viv_load_job_t *job, _viv_reply_load_image_first_frame_t *frame)
{
    _viv_preview_t preview = {frame->frame.hbitmap, frame->wide, frame->high, frame->wide, frame->high, FALSE};
    frame->frame.hbitmap = NULL;
    job->preview_only = TRUE;
    while (preview.hbitmap && !_viv_load_discarded(job) &&
           (UINT64)preview.wide * preview.high > FYTO_NEIGHBOR_PIXELS)
    {
        UINT wide = preview.wide / 2 + (preview.wide & 1);
        UINT high = preview.high / 2 + (preview.high & 1);
        HBITMAP reduced = _viv_make_half_bitmap(preview.hbitmap, preview.wide, preview.high, wide, high, TRUE);
        DeleteObject(preview.hbitmap);
        preview.hbitmap = reduced;
        preview.wide = wide;
        preview.high = high;
    }
    if (preview.hbitmap && !_viv_load_discarded(job))
    {
        _viv_reply_add(job, _VIV_REPLY_LOAD_IMAGE_PREVIEW, sizeof(preview), &preview);
        return TRUE;
    }
    if (preview.hbitmap) DeleteObject(preview.hbitmap);
    return TRUE;
}

static BOOL _viv_reply_still_frame(_viv_load_job_t *job, _viv_reply_load_image_first_frame_t *frame)
{
    int mip_wide, mip_high;
    UINT render_wide = job->render_wide, render_high = job->render_high;
    if (_viv_loading_in_background(job) && !_viv_cache_image_fits(frame->wide, frame->high, 1))
        return _viv_reply_reduced_bitmap(job, frame);
    if (!_viv_load_discarded(job))
    {
        UINT wide = frame->wide, high = frame->high;
        while ((UINT64)wide * high > FYTO_NEIGHBOR_PIXELS)
        {
            wide = wide / 2 + (wide & 1);
            high = high / 2 + (high & 1);
        }
        render_wide = min(render_wide, wide);
        render_high = min(render_high, high);
        frame->frame_count = 1;
        frame->frame.top_down = TRUE;
        _viv_get_mipmap(frame->frame.hbitmap, frame->wide, frame->high,
            render_wide, render_high, &mip_wide, &mip_high, &frame->frame.mipmap, TRUE);
        if (!_viv_load_discarded(job))
        {
            _viv_reply_add(job, _VIV_REPLY_LOAD_IMAGE_FIRST_FRAME, sizeof(*frame), frame);
            return TRUE;
        }
    }
    DeleteObject(frame->frame.hbitmap);
    frame->frame.hbitmap = NULL;
    if (frame->frame.mipmap)
    {
        _viv_mipmap_free(frame->frame.mipmap);
        frame->frame.mipmap = NULL;
    }
    return FALSE;
}

#ifdef FYTO_HAVE_TURBO_JPEG
// Exact size the UI will paint an image of this size at, clamped so a prefetch
// never upscales. FALSE when this job did not ask for a display-size bitmap.
// Decode thread: reads only job fields.
static BOOL _viv_job_display_target(const _viv_load_job_t *job, int image_wide, int image_high,
    int *target_wide, int *target_high)
{
    int wide, high;
    if (!job->display_prefetch || image_wide < 1 || image_high < 1) return FALSE;
    if (!_viv_display_target_in_env(&job->fit_env, image_wide, image_high, &wide, &high)) return FALSE;
    /* A prefetch never upscales: when the window is bigger than the image the
       ordinary full frame is used instead. */
    if (wide > image_wide) wide = image_wide;
    if (high > image_high) high = image_high;
    *target_wide = wide;
    *target_high = high;
    return TRUE;
}

// Post a prefetch preview at exactly the size the window will paint, reduced
// from an already decoded (and already oriented) frame. Takes ownership of
// *bitmap when it succeeds. FALSE means the caller still owns the frame.
static BOOL _viv_reply_display_frame(_viv_load_job_t *job, HBITMAP *bitmap, int wide, int high)
{
    int target_wide = 0, target_high = 0;
    HBITMAP reduced;
    _viv_preview_t preview;

    if (!job->display_prefetch || !*bitmap || wide < 1 || high < 1) return FALSE;
    if (!_viv_job_display_target(job, wide, high, &target_wide, &target_high)) return FALSE;
    if (target_wide >= wide && target_high >= high) return FALSE;
    reduced = fyto_image_dib(target_wide, target_high, 32, NULL);
    if (!reduced || !_viv_box_scale(*bitmap, wide, high, reduced, target_wide, target_high, TRUE))
    {
        if (reduced) DeleteObject(reduced);
        return FALSE;
    }
    DeleteObject(*bitmap);
    *bitmap = NULL;
    if (_viv_load_stop_state(job) == _VIV_LOAD_DISCARD)
    {
        DeleteObject(reduced);
        return TRUE;
    }
    preview.hbitmap = reduced;
    preview.wide = target_wide;
    preview.high = target_high;
    preview.image_wide = wide;
    preview.image_high = high;
    preview.defer_detail = TRUE;
    preview.display = TRUE;
    job->preview_only = TRUE;
    _viv_reply_add(job, _VIV_REPLY_LOAD_IMAGE_PREVIEW, sizeof(preview), &preview);
    return TRUE;
}

// Decode a JPEG straight to the size the window will paint and post it as the
// preview. The DCT scale chosen is the smallest one that still covers the
// target, so a 24 MP photo costs a 1/4 decode instead of a full one and the
// result needs no scaling on the UI thread. Rotated images and ICC profiles
// libjpeg cannot apply keep the ordinary path (the frame is reduced afterwards).
static BOOL _viv_jpeg_display_preview(_viv_load_job_t *job, fyto_wic_image *jpeg, int orientation)
{
    UINT target_wide = 0, target_high = 0, decode_wide, decode_high, denominator = 0;
    UINT wide = 0, high = 0;
    UINT image_wide = jpeg->wide, image_high = jpeg->high;
    BOOL transpose = orientation >= 5 && orientation <= 8;
    HBITMAP bitmap, scaled;
    _viv_preview_t preview;

    if (!job->display_prefetch) return FALSE;
    if (jpeg->icc.state == FYTO_ICC_UNSUPPORTED) return FALSE;
    if (transpose) { image_wide = jpeg->high; image_high = jpeg->wide; }
    if (!_viv_job_display_target(job, (int)image_wide, (int)image_high,
        (int *)&target_wide, (int *)&target_high)) return FALSE;
    /* Nothing to downscale: the ordinary preview/full path is just as good. */
    if ((UINT64)target_wide * target_high >= (UINT64)jpeg->wide * jpeg->high) return FALSE;

    {
        UINT d;
        for (d = 8; d >= 1; d >>= 1)
        {
            decode_wide = (image_wide + d - 1) / d;
            decode_high = (image_high + d - 1) / d;
            if (decode_wide >= target_wide && decode_high >= target_high)
            {
                denominator = d;
                break;
            }
        }
    }
    if (!denominator) return FALSE;

    fyto_cold_trace("decode-begin",job->filename,target_wide,target_high,denominator);
    bitmap = fyto_jpeg_decode_image(jpeg,
        jpeg->wide, jpeg->high, denominator, 32, &wide, &high,
        jpeg->cancelled, jpeg->cancel_context);
    fyto_cold_trace("decode-end",job->filename,wide,high,denominator);
    if (!bitmap) return FALSE;
    if (orientation > 1) {
        HBITMAP oriented = fyto_orient_display_bitmap(bitmap, orientation, _viv_load_discarded, job);
        DeleteObject(bitmap);
        bitmap = oriented;
        if (!bitmap) return FALSE;
        if (transpose) { UINT swap = wide; wide = high; high = swap; }
    }
    scaled = bitmap;
    if (wide != target_wide || high != target_high)
    {
        scaled = fyto_image_dib(target_wide, target_high, 32, NULL);
        if (!scaled ||
            !_viv_box_scale(bitmap, (int)wide, (int)high, scaled, (int)target_wide, (int)target_high, TRUE))
        {
            if (scaled) DeleteObject(scaled);
            DeleteObject(bitmap);
            return FALSE;
        }
        DeleteObject(bitmap);
    }
    fyto_cold_trace("scale-end",job->filename,target_wide,target_high,0);
    if(!fyto_icc_apply_bitmap(jpeg,scaled)){DeleteObject(scaled);return FALSE;}
    if (_viv_load_stop_state(job) == _VIV_LOAD_DISCARD)
    {
        DeleteObject(scaled);
        return TRUE;
    }
    fyto_cold_trace("preview-post",job->filename,target_wide,target_high,0);
    preview.hbitmap = scaled;
    preview.wide = target_wide;
    preview.high = target_high;
    preview.image_wide = image_wide;
    preview.image_high = image_high;
    /* Ordinary browsing retains display pixels. Zoom and export operations
       explicitly request original pixels through the detail action queue. */
    preview.defer_detail = TRUE;
    preview.display = TRUE;
    job->preview_only = TRUE;
    _viv_reply_add(job, _VIV_REPLY_LOAD_IMAGE_PREVIEW, sizeof(preview), &preview);
    return TRUE;
}
#endif

static BOOL _viv_load_fast_jpeg(_viv_load_job_t *job, IStream *stream, int *known_orientation, _viv_reply_load_image_first_frame_t *frame)
{
    fyto_wic_image jpeg = {0};
    BOOL loaded = FALSE, codec_closed = FALSE;
    IStream *input = fyto_jpeg_stream_create(stream, _viv_load_discarded, job);

#ifdef FYTO_HAVE_TURBO_JPEG
    fyto_jpeg_set_input(&jpeg, stream, _viv_load_discarded, job);
#endif
    fyto_cold_trace("header-begin",job->filename,0,0,0);
    if (fyto_jpeg_open(&jpeg, input ? input : stream, job->use_icm))
    {
        fyto_cold_trace("header-end",job->filename,jpeg.wide,jpeg.high,0);
        BOOL reduce = _viv_loading_in_background(job) && !_viv_cache_image_fits(jpeg.wide, jpeg.high, 1);
        int orientation = job->use_orientation ? fyto_jpeg_orientation(&jpeg) : 0;
        if (orientation < 0) orientation = os_get_orientation(job->filename);
        *known_orientation = orientation;
#ifdef FYTO_HAVE_TURBO_JPEG
        if (!job->have_preview && !_viv_load_stop_state(job) &&
            _viv_jpeg_display_preview(job, &jpeg, orientation))
        {
            loaded = TRUE;
        }
#endif
        if (!loaded && !job->have_preview && !_viv_load_stop_state(job) &&
            (reduce || (UINT64)jpeg.wide * jpeg.high >= 8000000))
        {
            _viv_preview_t preview = {0};
            UINT edge = min(2048, max(960, max(job->render_wide, job->render_high)));
            preview.hbitmap = fyto_jpeg_preview(&jpeg, edge, &preview.wide, &preview.high);
            if (preview.hbitmap)
            {
                preview.image_wide = jpeg.wide;
                preview.image_high = jpeg.high;
                if (orientation > 1)
                {
                    HBITMAP oriented = _viv_orientate_hbitmap(preview.hbitmap, orientation);
                    DeleteObject(preview.hbitmap);
                    preview.hbitmap = oriented;
                    if (orientation >= 5 && orientation <= 8)
                    {
                        UINT wide = preview.wide;
                        preview.wide = preview.high;
                        preview.high = wide;
                        preview.image_wide = jpeg.high;
                        preview.image_high = jpeg.wide;
                    }
                }
                if (preview.hbitmap)
                {
                    if (_viv_load_discarded(job)) DeleteObject(preview.hbitmap);
                    else
                    {
                        preview.defer_detail = job->display_prefetch;
                        if (preview.defer_detail || (reduce && _viv_loading_in_background(job)))
                        {
                            job->preview_only = TRUE;
                            loaded = TRUE;
                        }
                        _viv_reply_add(job, _VIV_REPLY_LOAD_IMAGE_PREVIEW, sizeof(preview), &preview);
                    }
                }
            }
        }

        if (!loaded && reduce && _viv_loading_in_background(job))
        {
            job->preview_only = TRUE;
            loaded = TRUE;
        }
        if (!loaded && !_viv_load_discarded(job))
        {
            frame->frame.hbitmap = fyto_jpeg_full(&jpeg, orientation, &frame->wide, &frame->high);
            /* The DIB owns its pixels. Release the decoder's full-resolution
               intermediates before allocating the display/mipmap chain. */
            fyto_wic_close(&jpeg);
            codec_closed = TRUE;
            if (frame->frame.hbitmap)
            {
                if (_viv_reply_display_frame(job, &frame->frame.hbitmap,
                    (int)frame->wide, (int)frame->high))
                    loaded = TRUE;
                else
                    loaded = _viv_reply_still_frame(job, frame);
            }
        }
    }

    if (!codec_closed) fyto_wic_close(&jpeg);
    if (input) input->lpVtbl->Release(input);
    return loaded;
}

static DWORD WINAPI _viv_load_image_thread_proc(void *param)
{
    fyto_cold_trace("worker",((_viv_load_job_t *)param)->filename,0,0,0);
    _viv_load_job_t *job = param;
	_viv_reply_load_image_first_frame_t first_frame;
	IStream *stream;
	int ret;
	BOOL jpeg_file = FALSE;
    int png_flags = -1;
    UINT64 png_pixels = 0;
#ifdef FYTO_HAVE_AVX_PNG
    DWORD file_size = 0;
#endif
	DWORD tickstart;

	tickstart = GetTickCount();
	
	CoInitializeEx(NULL, COINIT_APARTMENTTHREADED|COINIT_DISABLE_OLE1DDE);

	first_frame.wide = 0;
	first_frame.high = 0;
	first_frame.frame_count = 0;
	first_frame.frame.hbitmap = 0;
	first_frame.frame.mipmap = 0;
	first_frame.frame.delay = 0;
    first_frame.frame.top_down = FALSE;

	ret = 0;
	stream = NULL;
	
	debug_printf("%s %S...\n",job->prefetch ? "PRELOAD" : "LOAD",job->filename);
	
	if(!_viv_load_discarded(job))
	{
		HANDLE h;
		
		h = CreateFile(job->filename,GENERIC_READ,FILE_SHARE_READ|FILE_SHARE_WRITE|((os_major_version >= 5) ? FILE_SHARE_DELETE : 0),0,OPEN_EXISTING,FILE_FLAG_SEQUENTIAL_SCAN,0);
		if (h != INVALID_HANDLE_VALUE)
		{
            DWORD size,high=0,peeked=0;BYTE signature[33];LARGE_INTEGER zero={0};
            HANDLE global_handle;
            BOOL rewind_ok;
            if(ReadFile(h,signature,sizeof(signature),&peeked,NULL) && peeked>=3 &&
                signature[0]==0xff && signature[1]==0xd8 && signature[2]==0xff){
                jpeg_file=TRUE;
                stream=fyto_file_stream_take(h,_viv_load_discarded,job);
                if(stream)h=INVALID_HANDLE_VALUE;
            }
            if(h!=INVALID_HANDLE_VALUE && peeked>=24 &&
                !memcmp(signature,"\211PNG\r\n\032\n",8) &&
                _viv_loading_in_background(job) &&
                (UINT64)fyto_png_u32(signature+16)*fyto_png_u32(signature+20)>job->prefetch_pixels){
                job->prefetch_skipped=TRUE;job->preview_only=TRUE;ret=1;CloseHandle(h);h=INVALID_HANDLE_VALUE;
            }
            if(h!=INVALID_HANDLE_VALUE && peeked>=4 &&
                ((!memcmp(signature,"II\052\0",4)) || (!memcmp(signature,"MM\0\052",4)))){
                stream=fyto_file_stream_take(h,_viv_load_discarded,job);
                if(stream){
                    h=INVALID_HANDLE_VALUE;
                    if(_viv_loading_in_background(job)){
                        fyto_wic_image header={0};WICPixelFormatGUID format;UINT frames=1;
                        if(fyto_wic_open(&header,&CLSID_WICTiffDecoder,stream,&format)){
                            IWICBitmapDecoder_GetFrameCount(header.decoder,&frames);
                            if(!_viv_cache_image_fits(header.wide,header.high,frames)){
                                job->prefetch_skipped=TRUE;job->preview_only=TRUE;ret=1;
                            }
                        }
                        fyto_wic_close(&header);
                    }
                    stream->lpVtbl->Seek(stream,zero,STREAM_SEEK_SET,NULL);
                }
            }
            rewind_ok=h!=INVALID_HANDLE_VALUE && SetFilePointerEx(h,zero,NULL,FILE_BEGIN);
            if(!jpeg_file && rewind_ok){
            SetLastError(NO_ERROR);
            size=GetFileSize(h,&high);
			
			global_handle = (!high && (size!=INVALID_FILE_SIZE || GetLastError()==NO_ERROR)) ? GlobalAlloc(GMEM_MOVEABLE,size) : NULL;
			if (global_handle)
			{
				char *buf;
				
				buf = (char *)GlobalLock(global_handle);
				
				if (buf)
				{
					DWORD numread;
					DWORD totreadsize;
					char *d;
					
					d = buf;
					totreadsize = size;
					
					while(totreadsize)
					{
						DWORD readsize;

                        if (_viv_load_stop_state(job) == _VIV_LOAD_DISCARD) break;

						readsize = 1 * 1024 * 1024;
						
						if (readsize > totreadsize)
						{
							readsize = totreadsize;
						}
						
						if (ReadFile(h,d,readsize,&numread,0))
						{
							if (!numread)
							{
								break;
							}

							d += numread;
							totreadsize -= numread;
						}
						else
						{
							break;
						}
					}

                    jpeg_file = totreadsize == 0 && size >= 3 &&
                        (BYTE)buf[0] == 0xff && (BYTE)buf[1] == 0xd8 && (BYTE)buf[2] == 0xff;
                    if (totreadsize == 0 && !jpeg_file)
                        {
                        png_flags = fyto_png_flags((const BYTE *)buf, size, job->use_orientation, job->use_icm);
                        if (size >= 24 && !memcmp(buf, "\211PNG\r\n\032\n", 8) && !memcmp(buf + 12, "IHDR", 4))
                            png_pixels = (UINT64)fyto_png_u32((const BYTE *)buf + 16) *
                                fyto_png_u32((const BYTE *)buf + 20);
#ifdef FYTO_HAVE_AVX_PNG
                        file_size = size;
#endif
                    }
					GlobalUnlock(global_handle);
					
					if (totreadsize == 0)
					{
						HRESULT hresult;
						
						hresult = CreateStreamOnHGlobal(global_handle,TRUE,&stream);
						
						if (SUCCEEDED(hresult))
						{
							debug_printf("got stream in %f seconds\n",(double)(GetTickCount()-tickstart) * 0.001);
							
							// the stream owns this handle now.
							global_handle = 0;
						}
						else
						{
							debug_printf("CreateStreamOnHGlobal %x\n",hresult);
							stream = 0;
						}
					}
				}
				
				if (global_handle)
				{
					GlobalFree(global_handle);
				}
			}

            }
            if(h!=INVALID_HANDLE_VALUE)CloseHandle(h);
		}
		else
		{
			debug_printf("CreateFile %x\n",GetLastError());
		}
	}


/*
	// webp uses hglobals
	{
		IStream *my_stream;
		
		if (SUCCEEDED(SHCreateStreamOnFileEx(job->filename,STGM_READ,FILE_ATTRIBUTE_NORMAL,FALSE,NULL,&my_stream)))
		{
			// stream owns my_stream now.
			stream = my_stream;
		}
	}
*/

	if (stream)
	{
        int orientation = -1;

        if (png_pixels > job->prefetch_pixels && _viv_loading_in_background(job))
        {
            job->prefetch_skipped = TRUE;
            job->preview_only = TRUE;
            ret = 1;
        }
        else if (jpeg_file && _viv_load_fast_jpeg(job, stream, &orientation, &first_frame))
            ret = 1;
        if (!ret && png_flags >= 0 && (_viv_load_stop_state(job) != _VIV_LOAD_DISCARD))
        {
            BOOL alpha = (png_flags & FYTO_PNG_ALPHA) != 0;
#ifdef FYTO_HAVE_AVX_PNG
            if (!(png_flags & FYTO_PNG_ICC))
                first_frame.frame.hbitmap = fyto_png_wuffs(stream, file_size, alpha,
                    &first_frame.wide, &first_frame.high, _viv_load_discarded, job);
#endif
            if (!first_frame.frame.hbitmap && !_viv_load_discarded(job))
                first_frame.frame.hbitmap = fyto_png_full(stream, alpha, job->use_icm,
                    &first_frame.wide, &first_frame.high);
            if (first_frame.frame.hbitmap)
                ret = _viv_reply_still_frame(job, &first_frame);
        }
        if (!ret && (_viv_load_stop_state(job) != _VIV_LOAD_DISCARD) &&
            !lstrcmpiW(PathFindExtensionW(job->filename),L".ico"))
        {
            LARGE_INTEGER start={0};
            stream->lpVtbl->Seek(stream,start,STREAM_SEEK_SET,NULL);
            first_frame.frame.hbitmap=fyto_icon_full(stream,job->use_icm,
                &first_frame.wide,&first_frame.high);
            if(first_frame.frame.hbitmap)ret=_viv_reply_still_frame(job,&first_frame);
        }
        if (!ret && (_viv_load_stop_state(job) != _VIV_LOAD_DISCARD))
        {
            void *image = NULL;
            int load_ret;

            if (orientation < 0)
                orientation = job->use_orientation ? os_get_orientation(job->filename) : 0;
            if (jpeg_file || png_flags >= 0)
            {
                LARGE_INTEGER start = {0};
                stream->lpVtbl->Seek(stream, start, STREAM_SEEK_SET, NULL);
            }
			// not implemented.
			load_ret = 1; 
			
			if ((os_GdipLoadImageFromStream) && (os_GdipLoadImageFromStreamICM) && (os_GdipGetImageWidth) && (os_GdipGetImageHeight) && (os_GdipImageGetFrameDimensionsCount) && (os_GdipImageGetFrameDimensionsList) && (os_GdipImageGetFrameCount) && (os_GdipGetPropertyItemSize) && (os_GdipGetPropertyItem) && (os_GdipImageSelectActiveFrame) && (os_GdipGetImageFlags) && (os_GdipDisposeImage) && (os_GdipCreateFromHDC) && (os_GdipSetCompositingMode) && (os_GdipSetCompositingQuality) && (os_GdipSetInterpolationMode) && (os_GdipSetPixelOffsetMode) && (os_GdipSetSmoothingMode) && (os_GdipDrawImageRectI) && (os_GdipDeleteGraphics))
			{
				if (job->use_icm)
				{
					load_ret = os_GdipLoadImageFromStreamICM(stream,&image);
				}
				else
				{
					load_ret = os_GdipLoadImageFromStream(stream,&image);
				}
			}
			
			debug_printf("image %p\n",image);

			if (load_ret == 0)
			{
//				if (!_viv_load_stop_state(job))
				{
					if (os_GdipGetImageWidth(image,&first_frame.wide) == 0)
					{
						if (os_GdipGetImageHeight(image,&first_frame.high) == 0)
						{
							UINT count;
							int load_wide;
							int load_high;
							
							load_wide = first_frame.wide;
							load_high = first_frame.high;
							
							// apply orientation.
							switch (orientation)
							{
								case 2: // #define PHOTO_ORIENTATION_FLIPHORIZONTAL    2u
									break;
									
								case 5: // #define PHOTO_ORIENTATION_TRANSPOSE         5u
								case 6: // #define PHOTO_ORIENTATION_ROTATE270         6u
								case 7: // #define PHOTO_ORIENTATION_TRANSVERSE        7u
								case 8: // #define PHOTO_ORIENTATION_ROTATE90          8u
									{
										int temp;
										temp = first_frame.wide;
										first_frame.wide = first_frame.high;
										first_frame.high = temp;
									}
									break;
							}

							//First of all we should get the number of frame dimensions
							//Images considered by GDI+ as:
							//frames[animation_frame_index][how_many_animation];
							if (os_GdipImageGetFrameDimensionsCount(image,&count) == 0)
							{
								os_PropertyItem_t *frame_delay;
								
								frame_delay = NULL;
								
								//Now we should get the identifiers for the frame dimensions 
								{
									GUID *DimensionIDs;
									
									DimensionIDs = mem_alloc(sizeof(GUID) * count);
									
									if (os_GdipImageGetFrameDimensionsList(image,DimensionIDs,count) == 0)
									{
										//For gif image , we only care about animation set#0
										WCHAR strGuid[39];
										
										StringFromGUID2(&DimensionIDs[0], strGuid, 39);
										
										os_GdipImageGetFrameCount(image,&DimensionIDs[0],&first_frame.frame_count);

									}

									mem_free(DimensionIDs);
								}

                                if (_viv_loading_in_background(job) &&
                                    !_viv_cache_image_fits(first_frame.wide, first_frame.high, first_frame.frame_count))
                                {
                                    job->preview_only = TRUE;
                                    ret = 1;
                                    goto dispose_gdi_image;
                                }

								// get frame delays.
								if (first_frame.frame_count > 1)
								{
									UINT size;

									// PropertyTagFrameDelay 0x5100
									os_GdipGetPropertyItemSize(image,0x5100,&size);

									debug_printf("frame delay size %d\n",size);

									frame_delay = (os_PropertyItem_t *)mem_alloc(size);
									
									// PropertyTagFrameDelay 0x5100
									os_GdipGetPropertyItem(image,0x5100,size,frame_delay);
								}

								// draw frames.

								{
									HDC screen_hdc;
								
									screen_hdc = GetDC(0);
									
									if (screen_hdc)
									{
										HDC mem_hdc;
									
										mem_hdc = CreateCompatibleDC(screen_hdc);
										if (mem_hdc)
										{
											DWORD i;
											
											for(i=0;i<first_frame.frame_count;i++)
											{
												HBITMAP hbitmap;
												HGDIOBJ last_hbitmap;
												
												if ((i) && (_viv_load_stop_state(job)))
												{
													break;
												}
												
												hbitmap = fyto_image_dib(load_wide,load_high,32,NULL);
												if (hbitmap)
												{
													UINT image_flags;
													
													last_hbitmap = SelectObject(mem_hdc,hbitmap);
													
													os_GdipImageSelectActiveFrame(image,&_viv_FrameDimensionTime,i);

													os_GdipGetImageFlags(image,&image_flags);
													
													{
														void *g;
														int draw_ret;

														if (os_GdipCreateFromHDC(mem_hdc,&g) == 0)
														{
															if (image_flags & 2)
															{
                                                        fyto_fill_transparency_background(mem_hdc,load_wide,load_high);

                                                        os_GdipSetCompositingMode(g,0);
															}
															else
															{
																os_GdipSetCompositingMode(g,1);
															}

															os_GdipSetCompositingQuality(g,1);
															
															// Gdiplus::InterpolationModeNearestNeighbor
															os_GdipSetInterpolationMode(g,5);
															
															// Gdiplus::PixelOffsetModeNone
															os_GdipSetPixelOffsetMode(g,3);
															
															// Gdiplus::SmoothingModeNone
															os_GdipSetSmoothingMode(g,3);

															draw_ret = os_GdipDrawImageRectI(g,image,0,0,load_wide,load_high);
															if (draw_ret != 0)
															{
																debug_printf("DrawImage failed %d\n",draw_ret);
															}
															
															os_GdipDeleteGraphics(g);
														}
													}

													if (orientation > 1)
													{
														HBITMAP new_hbitmap;
														
														new_hbitmap = _viv_orientate_hbitmap(hbitmap,orientation);
														if (new_hbitmap)
														{
															DeleteObject(hbitmap);
															hbitmap = new_hbitmap;
														}
													}
													
													SelectObject(mem_hdc,last_hbitmap);
												
													if (i)
													{
														_viv_frame_t frame = {0};
														int mip_wide;
														int mip_high;

														frame.hbitmap = hbitmap;
														frame.mipmap = NULL;
														frame.delay = (((UINT *)frame_delay[0].value)[i]) * 10;
															
														if (!frame.delay)
														{
															frame.delay = 100;
														}
														
														_viv_get_mipmap(hbitmap,first_frame.wide,first_frame.high,job->render_wide,job->render_high,&mip_wide,&mip_high,&frame.mipmap, FALSE);

														_viv_reply_add(job, _VIV_REPLY_LOAD_IMAGE_ADDITIONAL_FRAME,sizeof(_viv_frame_t),&frame);
													}
													else
													{
														int mip_wide;
														int mip_high;

														first_frame.frame.hbitmap = hbitmap;
														first_frame.frame.top_down = FALSE;
														first_frame.frame.mipmap = NULL;
														first_frame.frame.delay = 0;
														
														if (first_frame.frame_count > 1)
														{
															first_frame.frame.delay = (((UINT *)frame_delay[0].value)[i]) * 10;
															
															if (!first_frame.frame.delay)
															{
																first_frame.frame.delay = 100;
															}
														}
															
														// preload first mipmap
														_viv_get_mipmap(hbitmap,first_frame.wide,first_frame.high,job->render_wide,job->render_high,&mip_wide,&mip_high,&first_frame.frame.mipmap, FALSE);
							
														_viv_reply_add(job, _VIV_REPLY_LOAD_IMAGE_FIRST_FRAME,sizeof(_viv_reply_load_image_first_frame_t),&first_frame);

														ret = 1;
													}
												}
											}
											
											DeleteDC(mem_hdc);
										}
										
										ReleaseDC(0,screen_hdc);
									}
								}

								if (frame_delay)
								{
									mem_free(frame_delay);
								}

								debug_printf("image loaded\n");
							}
						}
					}
				}

dispose_gdi_image:
				os_GdipDisposeImage(image);
			}
			else
			{
				_viv_webp_t viv_webp;
				
				debug_printf("GDIPlus failed to load image %S %d\n",job->filename,load_ret);
				
				viv_webp.job = job;
				viv_webp.screen_hdc = NULL;
				viv_webp.mem_hdc = NULL;
				viv_webp.frame_index = 0;
				viv_webp.last_delay = 0;
				viv_webp.orientation = orientation;
				
				if (webp_load(stream,&viv_webp,_viv_webp_info_proc,_viv_webp_frame_proc))
				{
					ret = 1;
				}
				else
				{
					debug_printf("libwebp failed to load image %S\n",job->filename);

					// we loaded at least one frame, so treat it as complete.
					if (viv_webp.frame_index > 0)
					{
						ret = 1;
					}
				}

				if (viv_webp.mem_hdc)
				{
					DeleteDC(viv_webp.mem_hdc);
				}

				if (viv_webp.screen_hdc)
				{
					ReleaseDC(NULL,viv_webp.screen_hdc);
				}
			}
		}

		stream->lpVtbl->Release(stream);				
	}
	else
	{
		debug_printf("Failed to create stream from %S\n",job->filename);
	}

	CoUninitialize();

	_viv_reply_add(job, ret ? _VIV_REPLY_LOAD_IMAGE_COMPLETE : _VIV_REPLY_LOAD_IMAGE_FAILED,0,0);
	
	debug_printf("loaded in %f seconds\n",(double)(GetTickCount()-tickstart) * 0.001);

    return 0;
}

static void _viv_reply_free(_viv_reply_t *e)
{
	switch (e->type)
	{
        case _VIV_REPLY_LOAD_IMAGE_PREVIEW:
            if (((_viv_preview_t *)(e + 1))->hbitmap)
                DeleteObject(((_viv_preview_t *)(e + 1))->hbitmap);
            break;

		case _VIV_REPLY_LOAD_IMAGE_FIRST_FRAME:
			
			if (((_viv_reply_load_image_first_frame_t *)(e+1))->frame.hbitmap)
			{
				DeleteObject(((_viv_reply_load_image_first_frame_t *)(e+1))->frame.hbitmap);
			}
		
			if (((_viv_reply_load_image_first_frame_t *)(e+1))->frame.mipmap)
			{
				_viv_mipmap_free(((_viv_reply_load_image_first_frame_t *)(e+1))->frame.mipmap);
			}

			break;

		case _VIV_REPLY_LOAD_IMAGE_ADDITIONAL_FRAME:
		
			if (((_viv_frame_t *)(e + 1))->hbitmap)
			{	
				DeleteObject(((_viv_frame_t *)(e + 1))->hbitmap);
			}

			if (((_viv_frame_t *)(e + 1))->mipmap)
			{	
				_viv_mipmap_free(((_viv_frame_t *)(e + 1))->mipmap);
			}
		
			break;
	}
	
	mem_free(e);
}

static _viv_reply_t *_viv_reply_add(_viv_load_job_t *job,DWORD type,DWORD size,void *data)
{
	_viv_reply_t *e;
	int is_first;
	
	is_first = 0;
	
	e = (_viv_reply_t *)mem_alloc(sizeof(_viv_reply_t) + size);
	
	e->job = job;
	e->type = type;
	e->size = size;
	
	os_copy_memory(e + 1,data,size);
	
	EnterCriticalSection(&_viv_cs);
	
	if (_viv_reply_start)
	{
		_viv_reply_last->next = e;
	}
	else
	{
		_viv_reply_start = e;
		is_first = 1;
	}
	
	_viv_reply_last = e;
	e->next = 0;
	
	LeaveCriticalSection(&_viv_cs);
	
	if (is_first)
	{
		PostMessage(_viv_hwnd,_VIV_WM_REPLY,0,0);
	}
	
	return e;
}

static void _viv_reply_clear_all(void)
{
	_viv_reply_t *e;
	
	EnterCriticalSection(&_viv_cs);
	
	e = _viv_reply_start;
	_viv_reply_start = 0;
	_viv_reply_last = 0;
	
	LeaveCriticalSection(&_viv_cs);
	
	while(e)
	{
		_viv_reply_t *next_e;
		
		next_e = e->next;
		
		_viv_reply_free(e);
		
		e = next_e;
	}
}

static void _viv_status_show(int show)
{
	if (show)
	{
		if (!_viv_status_hwnd)
		{
			// WS_EX_COMPOSITED stops flickering issues
			_viv_status_hwnd = os_CreateWindowEx(
				WS_EX_COMPOSITED,
				STATUSCLASSNAMEA,
				"",
				WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_CHILD | CCS_NOPARENTALIGN | CCS_NORESIZE | WS_VISIBLE,
				0,0,0,0,
				_viv_hwnd,(HMENU)VIV_ID_STATUS,os_hinstance,NULL);
				
			_viv_old_status_proc = os_set_window_proc(_viv_status_hwnd,_viv_status_proc);
		}
	}
	else
	{
		if (_viv_status_hwnd)
		{
			DestroyWindow(_viv_status_hwnd);

			_viv_status_hwnd = 0;
		}	
	}
	
	_viv_on_size();
}

static void _viv_controls_show(int show)
{
    show=0;
	if (show)
	{
		if (!_viv_toolbar_hwnd)
		{
			os_RegisterClassEx(
				CS_DBLCLKS,
				_viv_rebar_proc,
				0,
				LoadCursor(NULL,IDC_ARROW),
				(HBRUSH)(COLOR_WINDOW+1),
				"_VIV_REBAR",
				0);

			_viv_rebar_hwnd = os_CreateWindowEx(
				0,
				"_VIV_REBAR",
				"",
				WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_CHILD | WS_VISIBLE,
				0,0,0,0,
				_viv_hwnd,(HMENU)VIV_ID_TOOLBAR,os_hinstance,NULL);

			_viv_toolbar_hwnd = os_CreateWindowEx(
				0,
				TOOLBARCLASSNAMEA,
				"",
				WS_CLIPCHILDREN | WS_CLIPSIBLINGS | WS_CHILD | TBSTYLE_TRANSPARENT | TBSTYLE_LIST | TBSTYLE_FLAT | TBSTYLE_TOOLTIPS | CCS_NODIVIDER | CCS_NORESIZE | CCS_TOP,
				0,0,0,0,
				_viv_rebar_hwnd,(HMENU)VIV_ID_TOOLBAR,os_hinstance,NULL);
			
			SendMessage(_viv_toolbar_hwnd,TB_SETEXTENDEDSTYLE,0,TBSTYLE_EX_MIXEDBUTTONS|TBSTYLE_EX_HIDECLIPPEDBUTTONS|TBSTYLE_EX_DOUBLEBUFFER);
			SendMessage(_viv_toolbar_hwnd,TB_BUTTONSTRUCTSIZE,sizeof(TBBUTTON),0);
			
			_viv_toolbar_image_list = ImageList_Create((16 * os_logical_wide) / 96,(16 * os_logical_high) / 96,ILC_COLOR24|ILC_MASK,0,0);
			
			ImageList_AddIcon(_viv_toolbar_image_list,LoadIcon(os_hinstance,(LPCTSTR)IDI_PREV));
			ImageList_AddIcon(_viv_toolbar_image_list,LoadIcon(os_hinstance,(LPCTSTR)IDI_PLAY));
			ImageList_AddIcon(_viv_toolbar_image_list,LoadIcon(os_hinstance,(LPCTSTR)IDI_PAUSE));
			ImageList_AddIcon(_viv_toolbar_image_list,LoadIcon(os_hinstance,(LPCTSTR)IDI_NEXT));
			ImageList_AddIcon(_viv_toolbar_image_list,LoadIcon(os_hinstance,(LPCTSTR)IDI_BESTFIT));
			ImageList_AddIcon(_viv_toolbar_image_list,LoadIcon(os_hinstance,(LPCTSTR)IDI_1TO1));

			SendMessage(_viv_toolbar_hwnd,TB_SETIMAGELIST,0,(LPARAM)_viv_toolbar_image_list);

			{
				TBBUTTON buttons[8];
				int buttoni;
				
				buttoni = 0;
	
				buttons[buttoni].iBitmap = 0;
				buttons[buttoni].idCommand = VIV_ID_NAV_PREV;
				buttons[buttoni].fsState = TBSTATE_ENABLED;
				buttons[buttoni].fsStyle = TBSTYLE_BUTTON;
				buttons[buttoni].iString = (INT_PTR)l10n_wide(L"Previous Image");
				buttoni++;
				
				buttons[buttoni].iBitmap = 3;
				buttons[buttoni].idCommand = VIV_ID_NAV_NEXT;
				buttons[buttoni].fsState = TBSTATE_ENABLED;
				buttons[buttoni].fsStyle = TBSTYLE_BUTTON;
				buttons[buttoni].iString = (INT_PTR)l10n_wide(L"Next Image");
				buttoni++;
	
				buttons[buttoni].iBitmap = 0;
				buttons[buttoni].idCommand = 0;
				buttons[buttoni].fsState = 0;
				buttons[buttoni].fsStyle = TBSTYLE_SEP;
				buttons[buttoni].iString = 0;
				buttoni++;
				
				buttons[buttoni].iBitmap = 1;
				buttons[buttoni].idCommand = VIV_ID_SLIDESHOW_PLAY_ONLY;
				buttons[buttoni].fsState = TBSTATE_ENABLED;
				buttons[buttoni].fsStyle = TBSTYLE_BUTTON|TBSTYLE_CHECK|TBSTYLE_GROUP;
				buttons[buttoni].iString = (INT_PTR)l10n_wide(L"Play Slideshow");
				buttoni++;
	
				buttons[buttoni].iBitmap = 2;
				buttons[buttoni].idCommand = VIV_ID_SLIDESHOW_PAUSE_ONLY;
				buttons[buttoni].fsState = TBSTATE_ENABLED;
				buttons[buttoni].fsStyle = TBSTYLE_BUTTON|TBSTYLE_CHECK|TBSTYLE_GROUP;
				buttons[buttoni].iString = (INT_PTR)l10n_wide(L"Pause Slideshow");
				buttoni++;
	
				buttons[buttoni].iBitmap = 0;
				buttons[buttoni].idCommand = 0;
				buttons[buttoni].fsState = 0;
				buttons[buttoni].fsStyle = TBSTYLE_SEP;
				buttons[buttoni].iString = 0;
				buttoni++;
					
				buttons[buttoni].iBitmap = 4;
				buttons[buttoni].idCommand = VIV_ID_VIEW_BESTFIT;
				buttons[buttoni].fsState = TBSTATE_ENABLED;
				buttons[buttoni].fsStyle = TBSTYLE_BUTTON;
				buttons[buttoni].iString = (INT_PTR)l10n_wide(L"Best Fit");
				buttoni++;				
					
				buttons[buttoni].iBitmap = 5;
				buttons[buttoni].idCommand = VIV_ID_VIEW_1TO1;
				buttons[buttoni].fsState = TBSTATE_ENABLED;
				buttons[buttoni].fsStyle = TBSTYLE_BUTTON;
				buttons[buttoni].iString = (INT_PTR)l10n_wide(L"Actual Size");
				buttoni++;
					
				SendMessage(_viv_toolbar_hwnd,TB_ADDBUTTONS,8,(LPARAM)buttons);
			}

			_viv_toolbar_update_buttons();
			ShowWindow(_viv_toolbar_hwnd,SW_SHOW);
					
//			Toolba				
//			TB_ADDBUTTONS();
		}
	}
	else
	{
		if (_viv_toolbar_hwnd)
		{
			DestroyWindow(_viv_toolbar_hwnd);
			DestroyWindow(_viv_rebar_hwnd);

			_viv_toolbar_hwnd = 0;
			_viv_rebar_hwnd = 0;
		}	
		
		if (_viv_toolbar_image_list)
		{
			ImageList_Destroy(_viv_toolbar_image_list);
			
			_viv_toolbar_image_list = 0;
		}
	}
	
	_viv_on_size();
}

static const wchar_t *_viv_status_format_name(void)
{
	const wchar_t *ext;
	
	ext = _viv_frame_fd ? string_get_extension(_viv_frame_fd->cFileName) : L"";
	
	if ((!lstrcmpiW(ext,L"jpg")) || (!lstrcmpiW(ext,L"jpeg"))) return L"JPEG";
	if (!lstrcmpiW(ext,L"png")) return L"PNG";
	if (!lstrcmpiW(ext,L"gif")) return L"GIF";
	if (!lstrcmpiW(ext,L"bmp")) return L"BMP";
	if (!lstrcmpiW(ext,L"ico")) return L"ICO";
	if ((!lstrcmpiW(ext,L"tif")) || (!lstrcmpiW(ext,L"tiff"))) return L"TIFF";
	if (!lstrcmpiW(ext,L"webp")) return L"WEBP";
	
	return L"";
}

static void _viv_status_update(void)
{
	if (_viv_status_hwnd)
	{
		int part_array[1];
		wchar_t text[STRING_SIZE];
		wchar_t buf[STRING_SIZE];
		wchar_t size_text[STRING_SIZE];
		
		// One part across the whole footer: format / resolution / size.
		part_array[0] = -1;
		SendMessage(_viv_status_hwnd,SB_SETPARTS,1,(LPARAM)part_array);
		
		*text = 0;
		
		if (_viv_status_temp_text)
		{
			string_copy(text,_viv_status_temp_text);
		}
		else
		if ((_viv_load_image_thread) && ((!_viv_load_is_preload) || (_viv_should_activate_preload_on_load)))
		{
			string_copy(text,l10n_wide(L"Loading..."));
		}
		else
		if (_viv_file_not_found)
		{
			string_copy(text,l10n_wide(L"File not found."));
		}
		else
		if (_viv_load_failed)
		{
			string_copy(text,l10n_wide(L"Failed to load image."));
		}
		else
		if ((_viv_image_wide) && (_viv_image_high))
		{
			const wchar_t *format;
			
			format = _viv_status_format_name();
			
			if (*format)
			{
				string_cat(text,format);
				string_cat_utf8(text,(const utf8_t *)" \xc2\xb7 ");
			}
			
			string_format_number(buf,_viv_image_wide);
			string_cat(text,buf);
			string_cat_utf8(text,(const utf8_t *)" \xc3\x97 ");
			string_format_number(buf,_viv_image_high);
			string_cat(text,buf);
			
			if ((_viv_frame_fd) && (*_viv_frame_fd->cFileName))
			{
				LARGE_INTEGER size;
				
				size.HighPart = _viv_frame_fd->nFileSizeHigh;
				size.LowPart = _viv_frame_fd->nFileSizeLow;
				
				if (size.QuadPart)
				{
					NUMBERFMT numberfmt;
					
					string_format_number(buf,(size.QuadPart + 1023) / 1024);
					
					numberfmt.NumDigits = 0;
					numberfmt.LeadingZero = 0;
					numberfmt.Grouping = 3;
					numberfmt.lpThousandSep = L",";
					numberfmt.lpDecimalSep = L".";
					numberfmt.NegativeOrder = 0;
					
					if (GetNumberFormat(LOCALE_USER_DEFAULT,0,buf,&numberfmt,size_text,STRING_SIZE))
					{
						string_cat_utf8(text,(const utf8_t *)" \xc2\xb7 ");
						string_cat(text,size_text);
						string_cat_utf8(text,(const utf8_t *)" KB");
					}
				}
			}
		}
		else
		if (_viv_is_slideshow)
		{
			string_copy(text,l10n_wide(L"Slideshow playing"));
		}
		
		_viv_status_set(0,text);
	}
}

static void _viv_status_set(int part,const wchar_t *text)
{
	wchar_t oldtext[STRING_SIZE];
	
	*oldtext = 0;
	SendMessage(_viv_status_hwnd,SB_GETTEXTW,(WPARAM)part,(LPARAM)oldtext);
	
	if (string_compare(oldtext,text) != 0)
	{	
		SendMessage(_viv_status_hwnd,SB_SETTEXTW,(WPARAM)part,(LPARAM)text);
	}
}

static int _viv_get_status_high(void)
{
 return (_viv_status_hwnd && !_viv_toolbar_hwnd)?MulDiv(24,os_logical_high,96):0;
}

static int _viv_get_controls_high(void)
{
	if (_viv_toolbar_hwnd)
	{
		return (32 * os_logical_high) / 96;
	}
	
	return 0;
}

static LRESULT CALLBACK _viv_rebar_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	switch (msg) 
	{	
		case WM_LBUTTONDOWN:
			
			if (config_toolbar_move_window)
			{
				_viv_start_move_window();
				
				return 0;
			}
			
			break;
			
 case WM_NOTIFY:if(((NMHDR *)lParam)->hwndFrom==_viv_toolbar_hwnd && ((NMHDR *)lParam)->code==NM_CUSTOMDRAW){NMTBCUSTOMDRAW *d=(NMTBCUSTOMDRAW *)lParam;if(d->nmcd.dwDrawStage==CDDS_PREPAINT){RECT r;GetClientRect(_viv_toolbar_hwnd,&r);ui_fill(d->nmcd.hdc,&r,_viv_exif_background());return CDRF_NOTIFYITEMDRAW;}if(d->nmcd.dwDrawStage==CDDS_ITEMPREPAINT){_viv_footer_icon(d);return CDRF_SKIPDEFAULT;}}break;

		case WM_COMMAND:
			return SendMessage(_viv_hwnd,WM_COMMAND,wParam,lParam);
			
		case WM_PAINT:
		{
			RECT rect;
			int wide;
			int high;
			PAINTSTRUCT ps;
			
			GetClientRect(hwnd,&rect);
			wide = rect.right - rect.left;
			high = rect.bottom - rect.top;

			BeginPaint(hwnd,&ps);
			
            ui_fill(ps.hdc,&rect,_viv_exif_background());

			EndPaint(hwnd,&ps);
			
			return 0;
		}
			
		case WM_ERASEBKGND:
			return 1;
	}
	
	return DefWindowProc(hwnd,msg,wParam,lParam);
}

static LRESULT CALLBACK _viv_status_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	switch (msg) 
	{
 case WM_ERASEBKGND:return 1;
 case WM_PAINT:{PAINTSTRUCT ps;RECT r;HGDIOBJ old;HFONT ui_font=fyto_caption_create_font(os_logical_high);int i,count;BeginPaint(hwnd,&ps);GetClientRect(hwnd,&r);ui_fill(ps.hdc,&r,_viv_exif_background());SetTextColor(ps.hdc,ui_text(_viv_exif_background()));SetBkMode(ps.hdc,TRANSPARENT);old=SelectObject(ps.hdc,ui_font?ui_font:GetStockObject(DEFAULT_GUI_FONT));count=(int)SendMessage(hwnd,SB_GETPARTS,0,0);for(i=0;i<count;i++){wchar_t text[STRING_SIZE];text[0]=0;SendMessage(hwnd,SB_GETRECT,i,(LPARAM)&r);SendMessageW(hwnd,SB_GETTEXTW,i,(LPARAM)text);r.left+=4;r.right-=4;DrawTextW(ps.hdc,text,-1,&r,DT_CENTER|DT_SINGLELINE|DT_VCENTER|DT_END_ELLIPSIS);}SelectObject(ps.hdc,old);if(ui_font)DeleteObject(ui_font);EndPaint(hwnd,&ps);return 0;}
	
		case WM_LBUTTONDOWN:
		
			if (config_toolbar_move_window)
			{
				if (os_statusbar_index_from_x(hwnd,GET_X_LPARAM(lParam)) == 0)
				{
					_viv_start_move_window();

					return 0;
				}
			}
			
			break;
	}
	
	return CallWindowProc(_viv_old_status_proc,hwnd,msg,wParam,lParam);
}

static int _viv_toolbar_get_wide(void)
{
	if (_viv_toolbar_hwnd)
	{
		DWORD count;
		DWORD button_index;
		int min_x;
		int max_x;
		int got_x;
		
		count = (DWORD)SendMessage(_viv_toolbar_hwnd,TB_BUTTONCOUNT,0,0);
		got_x = 0;
		
		for(button_index=0;button_index<count;button_index++)
		{
		    RECT button_rect;
		    
		    if (SendMessage(_viv_toolbar_hwnd,TB_GETITEMRECT,button_index,(LPARAM)&button_rect))
		    {
				if (got_x)
				{
					if (button_rect.left < min_x)
					{
						min_x = button_rect.left;
					}

					if (button_rect.right > max_x)
					{
						max_x = button_rect.right;
					}
				}
				else
				{
					min_x = button_rect.left;
					max_x = button_rect.right;
					
					got_x = 1;
				}
		    }
		}
		
		if (got_x)
		{
			return max_x - min_x;
		}

/*		
{
	TBMETRICS tbmetrics;
	DWORD button_size;
	
	os_zero_memory(&tbmetrics,sizeof(TBMETRICS));
	
	tbmetrics.cbSize = sizeof(TBMETRICS);
	tbmetrics.dwMask = TBMF_PAD | TBMF_BARPAD | TBMF_BUTTONSPACING;
	
	SendMessage(_viv_toolbar_hwnd,TB_GETMETRICS,0,(LPARAM)&tbmetrics);

	debug_printf("TB_GETMETRICS cbSize %u %u %p\n",tbmetrics.cbSize,sizeof(TB_GETMETRICS),&tbmetrics);
	debug_printf("TB_GETMETRICS dwMask %u\n",tbmetrics.dwMask);
	debug_printf("TB_GETMETRICS cxPad %d\n",tbmetrics.cxPad);
	debug_printf("TB_GETMETRICS cyPad %d\n",tbmetrics.cyPad);
	debug_printf("TB_GETMETRICS cxBarPad %d\n",tbmetrics.cxBarPad);
	debug_printf("TB_GETMETRICS cyBarPad %d\n",tbmetrics.cyBarPad);
	debug_printf("TB_GETMETRICS cxButtonSpacing %d\n",tbmetrics.cxButtonSpacing);
	debug_printf("TB_GETMETRICS cyButtonSpacing %d\n",tbmetrics.cyButtonSpacing);
	
	button_size = SendMessage(_viv_toolbar_hwnd,TB_GETBUTTONSIZE,0,0);
	debug_printf("TB_GETBUTTONSIZE wide %u\n",LOWORD(button_size));
	debug_printf("TB_GETBUTTONSIZE high %u\n",HIWORD(button_size));
	
	if (SendMessage(_viv_toolbar_hwnd,TB_GETMAXSIZE,0,(LPARAM)&size))
	{
		debug_printf("TB_GETMAXSIZE wide %u\n",size.cx);
		debug_printf("TB_GETMAXSIZE high %u\n",size.cy);
	}	
}*/

/*
		SIZE size;
		
		// doesn't work at all on win9x / older than common controls v6 
		if (SendMessage(_viv_toolbar_hwnd,TB_GETMAXSIZE,0,(LPARAM)&size))
		{
			return size.cx;
		}*/
	}
	
	return 0;
}

static void _viv_toolbar_update_buttons(void)
{
	/* Only toolbar button states change here; TB_SETBUTTONINFO repaints the
	   affected button. This used to invalidate the whole window, and it is
	   called from _viv_check_menus(), so every menu open re-rendered the
	   entire 24 MP image. */
	if (_viv_toolbar_hwnd)
	{
		TBBUTTONINFO tbbinfo;
		int rw;
		int rh;
		
		tbbinfo.cbSize = sizeof(TBBUTTONINFO);
		tbbinfo.dwMask = TBIF_STATE;
		tbbinfo.fsState = _viv_is_slideshow ? (TBSTATE_ENABLED | TBSTATE_CHECKED) : (TBSTATE_ENABLED);
		
		SendMessage(_viv_toolbar_hwnd,TB_SETBUTTONINFO,VIV_ID_SLIDESHOW_PLAY_ONLY,(LPARAM)&tbbinfo);
		
		tbbinfo.cbSize = sizeof(TBBUTTONINFO);
		tbbinfo.dwMask = TBIF_STATE;
		tbbinfo.fsState = _viv_is_slideshow ? (TBSTATE_ENABLED) : (TBSTATE_ENABLED | TBSTATE_CHECKED);
		
		SendMessage(_viv_toolbar_hwnd,TB_SETBUTTONINFO,VIV_ID_SLIDESHOW_PAUSE_ONLY,(LPARAM)&tbbinfo);
		
		_viv_get_render_size(&rw,&rh);
		
		tbbinfo.cbSize = sizeof(TBBUTTONINFO);
		tbbinfo.dwMask = TBIF_STATE;
		tbbinfo.fsState = ((rw == _viv_image_wide) && (rh == _viv_image_high)) ? (0) : (TBSTATE_ENABLED);
		
		SendMessage(_viv_toolbar_hwnd,TB_SETBUTTONINFO,VIV_ID_VIEW_1TO1,(LPARAM)&tbbinfo);
		
		tbbinfo.cbSize = sizeof(TBBUTTONINFO);
		tbbinfo.dwMask = TBIF_STATE;
		tbbinfo.fsState = ((_viv_zoom_pos == 0) && (!_viv_1to1)) ? (0) : (TBSTATE_ENABLED);
		
		SendMessage(_viv_toolbar_hwnd,TB_SETBUTTONINFO,VIV_ID_VIEW_BESTFIT,(LPARAM)&tbbinfo);
	}
}

static LRESULT CALLBACK _viv_fullscreen_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	switch(msg)
	{
		case WM_PAINT:
		{
			RECT rect;
			PAINTSTRUCT ps;
			
			GetClientRect(hwnd,&rect);
			BeginPaint(hwnd,&ps);
			/*
			{
				HBRUSH hbrush;
				
				hbrush = CreateSolidBrush(RGB(config_fullscreen_background_color_r,config_fullscreen_background_color_g,config_fullscreen_background_color_b));
				
				if (hbrush)
				{
					FillRect(ps.hdc,&rect,hbrush);
				
					DeleteObject(hbrush);
				}
			}
			*/
			EndPaint(hwnd,&ps);
			break;
		}
			
		case WM_ERASEBKGND:
			return 1;
	}
	
	return DefWindowProc(hwnd,msg,wParam,lParam);
}

static void _viv_status_set_temp_text(wchar_t *text)
{
	if (_viv_status_temp_text)
	{
		KillTimer(_viv_hwnd,VIV_ID_STATUS_TEMP_TEXT_TIMER);
		
		mem_free(_viv_status_temp_text);
		
		_viv_status_temp_text = 0;
	}
	
	if (text)
	{
		_viv_status_temp_text = string_alloc(text);
	}
	
	_viv_status_update();
	
	if (_viv_status_temp_text)
	{
		SetTimer(_viv_hwnd,VIV_ID_STATUS_TEMP_TEXT_TIMER,3000,0);
	}
}

static void _viv_status_update_temp_pos_zoom(void)
{
	wchar_t wbuf[STRING_SIZE];
	double x;
	double y;
	
	x = (double)((_viv_dst_pos_x - 500) / 500.0f);
	
	if (x < 0)
	{
		x -= 0.0005;
	}
	else
	{	
		x += 0.0005;
	}

	y = (float)((_viv_dst_pos_y - 500) / 500.0f);
	
	if (y < 0)
	{
		y -= 0.0005;
	}
	else
	{	
		y += 0.0005;
	}

	string_printf(wbuf,l10n_text("Pos %0.3f %0.3f, Zoom %0.3f %0.3f, Aspect Ratio %0.3f"),x,y,(float)_viv_dst_zoom_values[_viv_dst_zoom_x_pos],(float)_viv_dst_zoom_values[_viv_dst_zoom_y_pos],(_viv_dst_zoom_values[_viv_dst_zoom_x_pos] * (float)_viv_image_wide) / (_viv_dst_zoom_values[_viv_dst_zoom_y_pos] * (float)_viv_image_high));
			
	_viv_status_set_temp_text(wbuf);
}

static void _viv_status_update_temp_animation_rate(void)
{
	wchar_t wbuf[STRING_SIZE];

	string_printf(wbuf,l10n_text("Animation rate %0.3f"),_viv_animation_rates[_viv_animation_rate_pos]);
			
	_viv_status_set_temp_text(wbuf);
}

static void _viv_zoom_in(int out,int have_xy,int x,int y)
{
	POINT pt;

	_viv_explicit_fit = 0;
	
	if (have_xy)
	{
		pt.x = x;
		pt.y = y;
	}
	else
	{
		RECT rect;
		_viv_viewport_rect(&rect);
		pt.x = (rect.right - rect.left) / 2;
		pt.y = (rect.bottom - rect.top) / 2;
	}

	ClientToScreen(_viv_hwnd,&pt);
	
	_viv_do_mousewheel_action(0,MAKEWPARAM(0,out ? -120 : 120),pt.x,pt.y);
}

static void _viv_status_update_slideshow_rate(void)
{
	wchar_t wbuf[STRING_SIZE];
	const wchar_t *res;
	int r;
	
	if ((config_slideshow_rate / 3600000) && ((config_slideshow_rate % 3600000) == 0))
	{
		r = config_slideshow_rate / 3600000;
		res = l10n_wide(L"hours");
	}
	else
	if ((config_slideshow_rate / 60000) && ((config_slideshow_rate % 60000) == 0))
	{
		r = config_slideshow_rate / 60000;
		res = l10n_wide(L"minutes");
	}
	else
	if ((config_slideshow_rate / 1000) && ((config_slideshow_rate % 1000) == 0))
	{
		r = config_slideshow_rate / 1000;
		res = l10n_wide(L"seconds");
	}
	else
	{
		r = config_slideshow_rate;
		res = l10n_wide(L"milliseconds");
	}
	
	string_printf(wbuf,l10n_text("Slideshow rate %d %S"),r,res);
	
	_viv_status_set_temp_text(wbuf);
}

static void _viv_command_line_options(void)
{
	wchar_t *text_wbuf;
	wchar_t caption_wbuf[STRING_SIZE];
	
	text_wbuf = string_alloc_utf8(l10n_text("Usage:\012fyto.exe [/switches] [filename(s)]\012\012Switches:\012/slideshow\011Start a slideshow.\012/fullscreen\011Start fullscreen.\012/maximized\011Start maximized.\012/window\011\011Start windowed.\012/ontop\011\011Show on top of other windows.\012/minimal\011\011Borderless window.\012/x <x> /y <y> /width <width> /height <height>\012\011\011Set the Window position and size.\012/rate <rate>\011Set the slideshow rate in milliseconds.\012/name\011\011Sort by name.\012/path\011\011Sort by full path.\012/size\011\011Sort by size.\012/dm\011\011Sort by date modified.\012/dc\011\011Sort by date created.\012/ascending\011Sort in ascending order.\012/descending\011Sort in descending order.\012/shuffle\011\011Shuffle playlist.\012/<bmp|gif|ico|jpeg|jpg|png|tif|tiff|webp>\012\011\011Install association.\012/no<bmp|gif|ico|jpeg|jpg|png|tif|tiff|webp>\012\011\011Uninstall association.\012/appdata\011\011Save settings in appdata.\012/noappdata\011Save settings in exe path.\012/startmenu\011Add Start menu shortcuts.\012/nostartmenu\011Remove Start menu shortcuts.\012/install <path>\011Install to the specified path.\012/install-options <...> Run with the specified options after installation.\012/uninstall <path>\011Uninstall from the specified path.\012"));
		
	string_copy_utf8(caption_wbuf,"fyto");

	// MB_ICONQUESTION avoids the messagebeep.
	MessageBox(_viv_hwnd,
		text_wbuf,
		caption_wbuf,MB_OK|MB_ICONQUESTION);
		
	mem_free(text_wbuf);
}

static void _viv_install_association(DWORD flags)
{
	int i;
	
	for(i=0;i<_VIV_ASSOCIATION_COUNT;i++)
	{
		if (flags & (1 << i))
		{
			_viv_install_association_by_extension(_viv_association_extensions[i],_viv_association_descriptions[i],_viv_association_icon_locations[i]);
		}
	}
}

static void _viv_uninstall_association(DWORD flags)
{
	int i;
	
	for(i=0;i<_VIV_ASSOCIATION_COUNT;i++)
	{
		if (flags & 1 << i)
		{
			_viv_uninstall_association_by_extension(_viv_association_extensions[i]);
		}
	}
}

static void _viv_view_scroll(int mx,int my)
{
	int old_view_x;
	int old_view_y;

	old_view_x = _viv_view_x;
	old_view_y = _viv_view_y;

	_viv_view_set(_viv_view_x - mx,_viv_view_y - my,0);
	
	if (config_scroll_window && !config_show_exif)
	{
		// this is not working for stamimail?!?
		// probably a RTL issue.
		if (ScrollWindowEx(_viv_hwnd,old_view_x - _viv_view_x,old_view_y - _viv_view_y,0,0,0,0,SW_INVALIDATE) == ERROR)
		{
			debug_printf("scroll error %d\n",GetLastError());
		}
	}
	else
	{
		// this fixes the scroll bug for stamimail
		InvalidateRect(_viv_hwnd,0,FALSE);
	}
	
//	UpdateWindow(_viv_hwnd);
}

static void _viv_update_color_button_bitmap(HWND hwnd)
{	
	HBITMAP hbitmap;
	HDC screen_hdc;
	HDC mem_hdc;
	HGDIOBJ last_hbitmap;
	RECT rect;
	HBRUSH hbrush;
	COLORREF colorref;
	int wide;
	int high;
	
	wide = (64 * os_logical_wide) / 96;
	high = (13 * os_logical_high) / 96;
	
	colorref = (COLORREF)GetWindowLongPtr(hwnd,GWLP_USERDATA);
	
	screen_hdc = GetDC(0);
	mem_hdc = CreateCompatibleDC(screen_hdc);
	
	hbitmap = CreateCompatibleBitmap(screen_hdc,wide,high);

	last_hbitmap = SelectObject(mem_hdc,hbitmap);
	
	hbrush = CreateSolidBrush(colorref);

	rect.left = 1;
	rect.top = 1;
	rect.right = wide-1;
	rect.bottom = high-1;
	FillRect(mem_hdc,&rect,hbrush);
	ExcludeClipRect(mem_hdc,rect.left,rect.top,rect.right,rect.bottom);
	
	rect.left = 0;
	rect.top = 0;
	rect.right = wide;
	rect.bottom = high;
	FillRect(mem_hdc,&rect,(HBRUSH)GetStockObject(BLACK_BRUSH));

	DeleteObject(hbrush);
	
	SelectObject(mem_hdc,last_hbitmap);
	
	DeleteDC(mem_hdc);
	ReleaseDC(0,screen_hdc);
	
	last_hbitmap = (HBITMAP)SendMessage(hwnd,BM_SETIMAGE,IMAGE_BITMAP,(LPARAM)hbitmap);
	if (last_hbitmap)
	{
		DeleteObject(last_hbitmap);
	}
}

static void _viv_delete_color_button_bitmap(HWND hwnd)
{	
	HGDIOBJ last_hbitmap;
	
	last_hbitmap = (HBITMAP)SendMessage(hwnd,BM_SETIMAGE,IMAGE_BITMAP,0);
	
	if (last_hbitmap)
	{
		DeleteObject(last_hbitmap);
	}
}

static void _viv_get_command_name(wchar_t *wbuf,int command_index)
{
	wchar_t menu_wbuf[STRING_SIZE];
	
	*wbuf = 0;
	
	_viv_cat_command_menu_path(wbuf,_viv_commands[command_index].menu_id);

	_viv_get_menu_display_name(menu_wbuf,l10n_text(_viv_commands[command_index].name));
	
	string_cat(wbuf,menu_wbuf);
}

static void _viv_cat_command_menu_path(wchar_t *wbuf,int menu_index)
{
	int command_index;
	
	if (menu_index == _VIV_MENU_ROOT)
	{
		return;
	}
	
	command_index = _viv_command_index_from_command_id(menu_index);
	
	if (command_index != -1)
	{
		wchar_t menu_wbuf[STRING_SIZE];
		
		_viv_get_menu_display_name(menu_wbuf,l10n_text(_viv_commands[command_index].name));
		
		_viv_cat_command_menu_path(wbuf,_viv_commands[command_index].menu_id);
		
		string_cat(wbuf,menu_wbuf);
		string_cat_utf8(wbuf," | ");
	}
}

static int _viv_convert_menu_ini_name_ch(int ch)
{
	if ((ch >= 'A') && (ch <= 'Z'))
	{
		return ch - 'A' + 'a';	
	}

	if ((ch >= 'a') && (ch <= 'z'))
	{
		return ch;	
	}

	if ((ch >= '0') && (ch <= '9'))
	{
		return ch;	
	}

	if (ch == ' ')
	{
		return '_';
	}	
	
	return 0;
}

static utf8_t *_viv_cat_command_menu_ini_name_path(utf8_t *buf,int menu_index)
{
	int command_index;
	utf8_t *d;
	
	if (menu_index == _VIV_MENU_ROOT)
	{
		return buf;
	}
	
	d = buf;
	
	command_index = _viv_command_index_from_command_id(menu_index);
	
	if (command_index != -1)
	{
		const utf8_t *p;
		
		d = _viv_cat_command_menu_ini_name_path(d,_viv_commands[command_index].menu_id);
		
		p = _viv_commands[command_index].name;
		
		while(*p)
		{
			int ch;
			
			ch = _viv_convert_menu_ini_name_ch(*p);
			
			if (ch)
			{
				*d++ = ch;
			}

			p++;
		}
		
		*d++ = '_';
	}
	
	return d;
}

// make sure this is english only.
int viv_menu_name_to_ini_name(utf8_t *buf,int command_index)
{
	if (!(_viv_commands[command_index].flags & MF_POPUP))
	{
		if (!(_viv_commands[command_index].flags & MF_SEPARATOR))
		{
			if (!(_viv_commands[command_index].flags & MF_DELETE))
			{
				utf8_t *d;
				const utf8_t *p;
				
				d = buf;
				p = _viv_commands[command_index].name;
				
				d = _viv_cat_command_menu_ini_name_path(d,_viv_commands[command_index].menu_id);
				
				while(*p)
				{
					int ch;
					
					ch = _viv_convert_menu_ini_name_ch(*p);
					
					if (ch)
					{
						*d++ = ch;
					}

					p++;
				}
				
				*d++ = '_';
				*d++ = 'k';
				*d++ = 'e';
				*d++ = 'y';
				*d++ = 's';
				
				*d = 0;
				
				return 1;
			}
		}
	}
	
	return 0;
}

static void _viv_get_menu_display_name(wchar_t *buf,const utf8_t *menu_name)
{
	wchar_t *d;
	const wchar_t *p;
	wchar_t decoded[STRING_SIZE];
	
	d = buf;
	string_copy_utf8(decoded,menu_name);
	p = decoded;
	
	while(*p)
	{
		if ((*p == '&') && (p[1] == '&'))
		{
			*d++ = '&';
			p += 2;
			continue;
		}
		else
		if (*p == '&')
		{
		}
		else
		{
			*d++ = *p;	
		}
		
		p++;
	}
	
	*d = 0;
}

static int _viv_command_index_from_command_id(int command_id)
{
	int i;
	
	for(i=0;i<_VIV_COMMAND_COUNT;i++)
	{
		if (_viv_commands[i].command_id == command_id)
		{
			return i;
		}
	}
	
	return -1;
}

static int _viv_vk_to_text(wchar_t *wbuf,int vk)
{
	UINT scan_code;
	
	scan_code = MapVirtualKeyExW(vk,0,GetKeyboardLayout(GetCurrentThreadId()));
	
	if (scan_code)
	{
		LONG lParam;
		
		lParam = scan_code << 16;
		
		switch (vk)
		{
			case VK_CONTROL:
			case VK_SHIFT:
			case VK_MENU:
			case VK_LWIN:
			case VK_RWIN:
				// dont care
				lParam |= (1 << 25);
				break;

			case VK_HOME:
			case VK_END:
			case VK_PRIOR:
			case VK_NEXT:
			case VK_INSERT:
			case VK_DELETE:
			case VK_NUMLOCK:
			case VK_UP:
			case VK_DOWN:
			case VK_LEFT:
			case VK_RIGHT:
			case VK_DIVIDE:
				// extended
				lParam |= (1 << 24);
				break;
		}			

		if (GetKeyNameText(lParam,wbuf,STRING_SIZE))
		{
			return 1;
		}
	}
	
	return 0;
}

static void _viv_cat_key_mod(wchar_t *wbuf,int vk,const utf8_t *default_keytext)
{
	wchar_t keytext[STRING_SIZE];
	
	if (!_viv_vk_to_text(keytext,vk))
	{
		string_copy_utf8(keytext,default_keytext);
	}
	
	string_cat(wbuf,keytext);
	string_cat_utf8(wbuf,(const utf8_t *)"+");
}

static void _viv_get_key_text(wchar_t *wbuf,DWORD keyflags)
{
	wchar_t keytext[STRING_SIZE];
	
	*wbuf = 0;
	
	if (keyflags & CONFIG_KEYFLAG_CTRL)
	{
		_viv_cat_key_mod(wbuf,VK_CONTROL,"Ctrl");
	}
	
	if (keyflags & CONFIG_KEYFLAG_ALT)
	{
		_viv_cat_key_mod(wbuf,VK_MENU,"Alt");
	}
	
	if (keyflags & CONFIG_KEYFLAG_SHIFT)
	{
		_viv_cat_key_mod(wbuf,VK_SHIFT,"Shift");
	}
	
	if (_viv_vk_to_text(keytext,keyflags & CONFIG_KEYFLAG_VK_MASK))
	{
		string_cat(wbuf,keytext);
	}
}

static HMENU _viv_create_menu(void)
{
	HMENU hmenu;
	
	hmenu = CreateMenu();
	
	{
		int i;
		HMENU menus[_VIV_MENU_COUNT];
		
		for(i=1;i<_VIV_MENU_COUNT;i++)
		{
			menus[i] = 0;
		}
		menus[0] = hmenu;
		
		for(i=0;i<_VIV_COMMAND_COUNT;i++)
		{
			if (!(_viv_commands[i].flags & MF_OWNERDRAW))
			{
				wchar_t text_wbuf[STRING_SIZE];
				
				string_copy_utf8(text_wbuf,l10n_text(_viv_commands[i].name));

				if (_viv_commands[i].flags & MF_POPUP)
				{
					if (!menus[_viv_commands[i].command_id])
					{
						menus[_viv_commands[i].command_id] = CreatePopupMenu();
					}
					
					AppendMenu(menus[_viv_commands[i].menu_id],_viv_commands[i].flags & (~MF_DELETE),(UINT_PTR)menus[_viv_commands[i].command_id],text_wbuf);
				}
				else
				{
					int key_command_index;
					wchar_t key_text[STRING_SIZE];
					
					key_command_index = i;
					
					switch (_viv_commands[i].command_id)
					{
						case VIV_ID_FILE_DELETE:
							key_command_index = _viv_command_index_from_command_id(VIV_ID_FILE_DELETE_RECYCLE);
							break;
					}
					
					if (key_command_index >= 0)
					{
						if (_viv_key_list->start[key_command_index])
						{
							_viv_get_key_text(key_text,_viv_key_list->start[key_command_index]->key);
							
							string_cat_utf8(text_wbuf,(const utf8_t *)"\t");
							string_cat(text_wbuf,key_text);
						}
					}
					
					AppendMenu(menus[_viv_commands[i].menu_id],_viv_commands[i].flags & (~MF_DELETE),_viv_commands[i].command_id,text_wbuf);
				}
			}
		}
	}
	
	return hmenu;
}

static void _viv_key_add(_viv_key_list_t *key_list,int command_index,DWORD keyflags)
{	
	config_key_t *key;
	
	key = mem_alloc(sizeof(config_key_t));
	
	key->key = keyflags;
	
	if (key_list->start[command_index])
	{
		key_list->last[command_index]->next = key;
	}
	else
	{
		key_list->start[command_index] = key;
	}
	
	key->next = 0;
	key_list->last[command_index] = key;
}

static void _viv_key_clear(_viv_key_list_t *key_list,int command_index)
{	
	config_key_t *key;
	
	key = key_list->start[command_index];
	
	while(key)
	{
		config_key_t *next_key;
		
		next_key = key->next;
		
		mem_free(key);
		
		key = next_key;
	}								

	key_list->start[command_index] = 0;
	key_list->last[command_index] = 0;
}

static void _viv_key_list_copy(_viv_key_list_t *dst,const _viv_key_list_t *src)
{
	int i;

	_viv_key_clear_all(dst);
	
	for(i=0;i<_VIV_COMMAND_COUNT;i++)
	{
		config_key_t *key;

		key = src->start[i];
		
		while(key)
		{
			_viv_key_add(dst,i,key->key);
			
			key = key->next;
		}
	}
}

static void _viv_key_clear_all(_viv_key_list_t *list)
{
	// free keys
	int i;
	
	for(i=0;i<_VIV_COMMAND_COUNT;i++)
	{
		_viv_key_clear(list,i);
	}
}

static void _viv_key_list_init(_viv_key_list_t *list)
{
	// free keys
	int i;
	
	for(i=0;i<_VIV_COMMAND_COUNT;i++)
	{
		list->start[i] = 0;
		list->last[i] = 0;
	}
}

static LRESULT CALLBACK _viv_edit_key_edit_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	WNDPROC last_proc;
	
	last_proc = (WNDPROC)GetWindowLongPtr(hwnd,GWLP_USERDATA);
		
	switch(msg)
	{
		case WM_GETDLGCODE:
			return DLGC_WANTALLKEYS;
			
		case WM_SYSKEYDOWN:
		case WM_KEYDOWN:
		{
			int key_flags;
			int vk;
			
			key_flags = _viv_get_current_key_mod_flags();
			vk = wParam;
			
			switch(vk)
			{
				case VK_CONTROL:
				case VK_SHIFT:
				case VK_MENU:
				case VK_LWIN:
				case VK_RWIN:
					return 0;

	//FIXME:						
	//					case VK_PROCESSKEY:
	//						// restore IME hacked key.
	//						vk = ImmGetVirtualKey(msg->hwnd);
	//						break;
			}

			_viv_edit_key_set_key(hwnd,key_flags | vk);
			_viv_options_edit_key_changed(GetParent(hwnd));

			return 0;
		}
	}
		
	if ((msg == WM_LBUTTONDOWN) || (msg == WM_RBUTTONDOWN))
	{
		SetFocus(hwnd);
		
		return 0;
	}
	
	// ignore mouse messages.
	if ((msg >= WM_MOUSEFIRST) && (msg <= WM_MOUSELAST))
	{
		return 0;
	}

	// ignore keyboard messages.
	if ((msg >= WM_KEYFIRST) && (msg <= WM_KEYLAST))
	{
		return 0;
	}
			
	return CallWindowProc(last_proc,hwnd,msg,wParam,lParam);
}

static int _viv_get_current_key_mod_flags(void)
{
	int key_flags;
	
	key_flags = 0;
	
	if (GetKeyState(VK_CONTROL) < 0)
	{
		key_flags |= CONFIG_KEYFLAG_CTRL;
	}
	
	if (GetKeyState(VK_SHIFT) < 0)
	{
		key_flags |= CONFIG_KEYFLAG_SHIFT;
	}
	
	if (GetKeyState(VK_MENU) < 0)
	{
		key_flags |= CONFIG_KEYFLAG_ALT;
	}
	
	return key_flags;
}	

static void _viv_options_edit_key_changed(HWND hwnd)
{
	int keyflags;
	int command_index;
	
	keyflags = GetWindowLongPtr(hwnd,GWLP_USERDATA);
	
	ListBox_ResetContent(GetDlgItem(hwnd,IDC_EDIT_KEY_CURRENTLY_USED_BY_LIST));
	SetWindowRedraw(GetDlgItem(hwnd,IDC_EDIT_KEY_CURRENTLY_USED_BY_LIST),FALSE);
	
	for(command_index=0;command_index<_VIV_COMMAND_COUNT;command_index++)
	{
		config_key_t *key;
		
		key = _viv_key_list->start[command_index];
		
		while(key)
		{
			if (key->key == keyflags)
			{
				wchar_t command_wbuf[STRING_SIZE];
				
				_viv_get_command_name(command_wbuf,command_index);
				
				ListBox_AddString(GetDlgItem(hwnd,IDC_EDIT_KEY_CURRENTLY_USED_BY_LIST),command_wbuf);
			}
		
			key = key->next;
		}
	}

	ListBox_SetCurSel(GetDlgItem(hwnd,IDC_EDIT_KEY_CURRENTLY_USED_BY_LIST),0);

	SetWindowRedraw(GetDlgItem(hwnd,IDC_EDIT_KEY_CURRENTLY_USED_BY_LIST),TRUE);
}

static void _viv_edit_key_set_key(HWND hwnd,DWORD key_flags)
{
	wchar_t keytext_wbuf[STRING_SIZE];

	if (key_flags)
	{
		_viv_get_key_text(keytext_wbuf,key_flags);
	}
	else
	{
		keytext_wbuf[0] = 0;					
		SetWindowLongPtr(GetParent(hwnd),GWLP_USERDATA,0);
	}

	SetWindowLongPtr(GetParent(hwnd),GWLP_USERDATA,key_flags);

	SetWindowText(hwnd,keytext_wbuf);

	os_edit_move_caret_to_end(hwnd);
}

static void _viv_key_remove(_viv_key_list_t *keylist,int command_index,DWORD keyflags)
{
	config_key_t *key;
	
	key = keylist->start[command_index];
	
	keylist->start[command_index] = 0;
	keylist->last[command_index] = 0;
	
	while(key)
	{
		config_key_t *next_key;
		
		next_key = key->next;
		
		if (key->key == keyflags)
		{
			mem_free(key);
		}
		else
		{
			if (keylist->start[command_index])
			{
				keylist->last[command_index]->next = key;
			}
			else
			{
				keylist->start[command_index] = key;
			}
			
			keylist->last[command_index] = key;
			key->next = 0;
		}

		key = next_key;
	}
}

static void _viv_edit_key_remove_currently_used_by(_viv_key_list_t *keylist,DWORD keyflags)
{
	int command_index;
	
	for(command_index=0;command_index<_VIV_COMMAND_COUNT;command_index++)
	{
		_viv_key_remove(keylist,command_index,keyflags);
	}
}

//FIXME: we should timeout 
//FIXME: we should check for the process name voidImageViewer.exe rather than the window class name. -be careful when uninstalling as the non-admin process will be waiting for the admin process to exit.
static void _viv_close_existing_process(void)
{
	for(;;)
	{
		HWND hwnd;
		
		hwnd = FindWindowA("fyto",0);
		if (hwnd)
		{
			DWORD process_id;
			HANDLE process_handle;
			
			GetWindowThreadProcessId(hwnd,&process_id);
			
			process_handle = OpenProcess(SYNCHRONIZE,FALSE,process_id);

			SendMessage(hwnd,WM_CLOSE,0,0);
			
			if (process_handle)
			{
				WaitForSingleObject(process_handle,INFINITE);
			
				CloseHandle(process_handle);
			}
		}
		else
		{
			// no window open
			break;
		}
	}
}

static void _viv_uninstall_delete_file(const wchar_t *path,const utf8_t *filename)
{
	wchar_t full_path_and_filename[STRING_SIZE];
	
	string_path_combine_utf8(full_path_and_filename,path,filename);
	
	DeleteFile(full_path_and_filename);
}

static int _viv_is_start_menu_shortcuts(void)
{
	wchar_t special_folder_path_wbuf[STRING_SIZE];
	wchar_t path_wbuf[STRING_SIZE];
	int ret;
	
	ret = 0;

	// delete old english shortcuts
	// delete shortcuts
	if (os_get_special_folder_path(special_folder_path_wbuf,CSIDL_COMMON_PROGRAMS))
	{
		string_path_combine_utf8(path_wbuf,special_folder_path_wbuf,(const utf8_t *)"fyto");

		// make sure this directory exists!		
		if (GetFileAttributesW(path_wbuf) != INVALID_FILE_ATTRIBUTES)
		{
			// at least one item exists, ret = 2
			ret = 1;
		}
	}

	return ret;
}

static void _viv_install_start_menu_shortcuts(void)
{
	wchar_t special_folder_path_wbuf[STRING_SIZE];
	
	// always uninstall and reinstall
	// this allows us to switch between english and another language.
	_viv_uninstall_start_menu_shortcuts();

	// create shortcuts
	if (os_get_special_folder_path(special_folder_path_wbuf,CSIDL_COMMON_PROGRAMS))
	{
		wchar_t path_wbuf[STRING_SIZE];
		wchar_t exe_filename_wbuf[STRING_SIZE];
		wchar_t exe_path_wbuf[STRING_SIZE];
		wchar_t uninstall_filename_wbuf[STRING_SIZE];
		wchar_t lnk_wbuf[STRING_SIZE];
		
		string_path_combine_utf8(path_wbuf,special_folder_path_wbuf,(const utf8_t *)"fyto");

		// make sure this directory exists!		
		os_make_sure_path_exists(path_wbuf);

		// void image viewer.lnk
		_viv_get_exe_filename(exe_filename_wbuf);
		string_path_combine_utf8(lnk_wbuf,path_wbuf,"fyto.lnk");
		os_create_shell_link(exe_filename_wbuf,lnk_wbuf);
	
		// uninstall
		string_get_path_part(exe_path_wbuf,exe_filename_wbuf);
		string_path_combine_utf8(uninstall_filename_wbuf,exe_path_wbuf,(const utf8_t *)"Uninstall.exe");

		string_path_combine_utf8(lnk_wbuf,path_wbuf,"Uninstall.lnk");
		os_create_shell_link(uninstall_filename_wbuf,lnk_wbuf);
	}
}

static void _viv_uninstall_start_menu_shortcuts(void)
{
	wchar_t special_folder_path_wbuf[STRING_SIZE];
	wchar_t path_wbuf[STRING_SIZE];

	// delete old english shortcuts
	// delete shortcuts
	if (os_get_special_folder_path(special_folder_path_wbuf,CSIDL_COMMON_PROGRAMS))
	{
		wchar_t lnk_wbuf[STRING_SIZE];

		string_path_combine_utf8(path_wbuf,special_folder_path_wbuf,(const utf8_t *)"fyto");
		
		// localized.
		string_path_combine_utf8(lnk_wbuf,path_wbuf,"fyto.lnk");
		DeleteFile(lnk_wbuf);
		
		string_path_combine_utf8(lnk_wbuf,path_wbuf,"Uninstall.lnk");
		DeleteFile(lnk_wbuf);
		
		RemoveDirectory(path_wbuf);
	}
}

static void _viv_append_admin_param(wchar_t *wbuf,const utf8_t *param)
{
	string_cat_utf8(wbuf,(const utf8_t *)" /");
	string_cat_utf8(wbuf,param);
}

static void _viv_install_copy_file(const wchar_t *install_path,const wchar_t *temp_path,const utf8_t *filename,int critical)
{
	wchar_t dst_wbuf[STRING_SIZE];
	wchar_t src_wbuf[STRING_SIZE];
	
	string_path_combine_utf8(dst_wbuf,install_path,filename);
	string_path_combine_utf8(src_wbuf,temp_path,filename);
	
	if (!CopyFile(src_wbuf,dst_wbuf,FALSE))
	{
		if (critical)
		{
			debug_fatal("Error %d: unable to copy %S to %S",GetLastError(),src_wbuf,dst_wbuf);
		}
	}	
}

static void _viv_shuffle_playlist(void)
{
	if (_viv_playlist_count)
	{
		{
			LARGE_INTEGER counter;
			
			QueryPerformanceCounter(&counter);
			
			srand(counter.LowPart);
		}
		
		_viv_playlist_shuffle_allocated = _VIV_DEFAULT_SHUFFLE_ALLOCATED;
		
		while(_viv_playlist_shuffle_allocated < _viv_playlist_count)
		{
			_viv_playlist_shuffle_allocated *= 2;
		}
		
		// allocate indexes.
		_viv_playlist_shuffle_indexes = mem_alloc(_viv_playlist_shuffle_allocated * sizeof(_viv_playlist_t *));
		
		// fill in indexes
		{
			_viv_playlist_t **d;
			_viv_playlist_t *p;
		
			d = _viv_playlist_shuffle_indexes;
			p = _viv_playlist_start;
		
			while(p)
			{
				*d++ = p;
				
				p = p->next;
			}
		}
		
		// shuffle
		{
			int i;
			
			for(i=0;i<_viv_playlist_count-1;i++)
			{
				int j;
				_viv_playlist_t *tmp;
				
				j = i + rand() % (_viv_playlist_count - i);
				
				tmp = _viv_playlist_shuffle_indexes[i];
				_viv_playlist_shuffle_indexes[i] = _viv_playlist_shuffle_indexes[j];
				_viv_playlist_shuffle_indexes[j] = tmp;
			}
		}
	}
}

static void _viv_jumpto_on_size(HWND hwnd)
{
	RECT rect;
	int wide;
	int high;
	int edit_high;
	int button_wide;
	int button_high;
	int y;
	int edge;
	int list_high;

	GetClientRect(hwnd,&rect);
	wide = rect.right - rect.left;
	high = rect.bottom - rect.top;

	GetWindowRect(GetDlgItem(hwnd,IDC_JUMPTO_EDIT),&rect);
	edit_high = rect.bottom - rect.top;

	GetWindowRect(GetDlgItem(hwnd,IDOK),&rect);
	button_wide = rect.right - rect.left;
	button_high = rect.bottom - rect.top;

	edge = (12 * os_logical_high) / 96;
	y = edge;

	SetWindowPos(GetDlgItem(hwnd,IDC_JUMPTO_EDIT),0,edge,y,wide-edge-edge,edit_high,SWP_NOACTIVATE|SWP_NOZORDER);

	y += edit_high + (6 * os_logical_high) / 96;

	high -= button_high + edge;

	list_high = (high - y) - edge;
	if (list_high < 0)
	{
		list_high = 0;
	}

	SetWindowPos(GetDlgItem(hwnd,IDC_JUMPTO_LIST),0,edge,y,wide-edge-edge,list_high,SWP_NOACTIVATE|SWP_NOZORDER);

	y += list_high + edge;

	SetWindowPos(GetDlgItem(hwnd,IDOK),0,wide - edge - button_wide - edge - button_wide,y,button_wide,button_high,SWP_NOACTIVATE|SWP_NOZORDER);
	SetWindowPos(GetDlgItem(hwnd,IDCANCEL),0,wide - edge - button_wide,y,button_wide,button_high,SWP_NOACTIVATE|SWP_NOZORDER);
}

static void _viv_jumpto_on_search(HWND hwnd)
{
	wchar_t search_wbuf[STRING_SIZE];
	int is_path_search;
	
	GetDlgItemText(hwnd,IDC_JUMPTO_EDIT,search_wbuf,STRING_SIZE);
	
	SendDlgItemMessage(hwnd,IDC_JUMPTO_LIST,WM_SETREDRAW,FALSE,0);
	
	ListBox_ResetContent(GetDlgItem(hwnd,IDC_JUMPTO_LIST));
	
	is_path_search = 0;
	
	{
		const wchar_t *p;
		
		p = search_wbuf;

		while(*p)
		{
			if ((*p == '\\') || (*p == '/') || (*p == ':'))
			{
				is_path_search = 1;
				break;
			}
			
			p++;
		}
	}
	
	{
		int i;
		
		for(i=0;i<_viv_nav_item_count;i++)
		{
			const wchar_t *name;
			const wchar_t *search_name;
			
			name = string_get_filename_part(_viv_nav_items[i]->fd.cFileName);
			
			if (is_path_search)
			{
				search_name = _viv_nav_items[i]->fd.cFileName;
			}
			else
			{
				search_name = name;
			}
			
			if ((!(*search_wbuf)) || (StrStrI(search_name,search_wbuf)))
			{
				int lb_index;
				
				lb_index = ListBox_AddString(GetDlgItem(hwnd,IDC_JUMPTO_LIST),string_get_filename_part(name));
				
				ListBox_SetItemData(GetDlgItem(hwnd,IDC_JUMPTO_LIST),lb_index,i);
			}
		}
	}
	
	ListBox_SetCurSel(GetDlgItem(hwnd,IDC_JUMPTO_LIST),0);
	
	SendDlgItemMessage(hwnd,IDC_JUMPTO_LIST,WM_SETREDRAW,TRUE,0);
}

static void _viv_jumpto_open_sel(HWND hwnd)
{
	int lb_index;
	
	lb_index = ListBox_GetCurSel(GetDlgItem(hwnd,IDC_JUMPTO_LIST));

	if (lb_index != LB_ERR)
	{	
		int index;
		
		index = ListBox_GetItemData(GetDlgItem(hwnd,IDC_JUMPTO_LIST),lb_index);
	
		if ((index >= 0) && (index < _viv_nav_item_count))
		{
			_viv_open(&_viv_nav_items[index]->fd,0);
		}
	}
}
			
static LRESULT CALLBACK _viv_jumpto_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	if (msg == WM_INITDIALOG) { l10n_dialog(hwnd); }

	switch(msg)
	{
		case WM_INITDIALOG:
		{
			int cur_index;
			
			cur_index = LB_ERR;
				
			os_center_dialog(hwnd);
			
			_viv_nav_item_free_all();
			
			if (_viv_playlist_start)
			{
				_viv_playlist_t *d;
				
				d = _viv_playlist_start;
				while(d)
				{
					_viv_nav_item_add(&d->fd);
				
					d = d->next;
				}
			}
			else
			if (*_viv_current_fd->cFileName)
			{		
				WIN32_FIND_DATA fd;
				HANDLE h;
				wchar_t search_wbuf[STRING_SIZE];
				wchar_t path_wbuf[STRING_SIZE];

				string_get_path_part(path_wbuf,_viv_current_fd->cFileName);
				
				string_copy(search_wbuf,path_wbuf);
				string_cat_utf8(search_wbuf,(const utf8_t *)"\\*.*");

				h = FindFirstFile(search_wbuf,&fd);
				
				if (h != INVALID_HANDLE_VALUE)
				{
					for(;;)
					{
						if (_viv_is_valid_filename(&fd))
						{
							string_path_combine(search_wbuf,path_wbuf,fd.cFileName);
							string_copy_with_bufsize(fd.cFileName,MAX_PATH,search_wbuf);
							
							_viv_nav_item_add(&fd);
						}
						
						if (!FindNextFile(h,&fd)) break;
					}

					FindClose(h);
				}
			}
			
			if (_viv_nav_item_count)
			{
				_viv_nav_item_t **d;
				_viv_nav_item_t *navitem;
				
				_viv_nav_items = (_viv_nav_item_t **)mem_alloc(_viv_nav_item_count * sizeof(_viv_nav_item_t *));
				d = _viv_nav_items;
				
				navitem = __viv_nav_item_start;
				while(navitem)
				{
					*d++ = navitem;
					
					navitem = navitem->next;
				}
			}
			
			// sort by name 
			os_qsort(_viv_nav_items,_viv_nav_item_count,_viv_nav_compare);
			
			// find current.
			{
				_viv_nav_item_t **p;
				SIZE_T run;
				int index;
				
				p = _viv_nav_items;
				run = _viv_nav_item_count;
				index = 0;
				
				while(run)
				{
					if (string_compare((*p)->fd.cFileName,_viv_current_fd->cFileName) == 0)
					{
						cur_index = index;
					}
				
					index++;
					p++;
					run--;
				}
			}
			
			_viv_jumpto_on_size(hwnd);
			_viv_jumpto_on_search(hwnd);
			
			if (cur_index != LB_ERR)
			{
				ListBox_SetCurSel(GetDlgItem(hwnd,IDC_JUMPTO_LIST),cur_index);
				
				_viv_center_listbox_item(GetDlgItem(hwnd,IDC_JUMPTO_LIST),cur_index);
			}
			
			return TRUE;
		}
			
		case WM_COMMAND:
		
			switch(LOWORD(wParam))
			{
				case IDC_JUMPTO_EDIT:
					if (HIWORD(wParam) == EN_CHANGE)
					{
						_viv_jumpto_on_search(hwnd);
						break;
					}
					break;

				case IDC_JUMPTO_LIST:
					if (HIWORD(wParam) == LBN_DBLCLK)
					{
						_viv_jumpto_open_sel(hwnd);
						_viv_jump_ret = 1;
						break;
					}
					break;
					
				case IDOK:
					_viv_jumpto_open_sel(hwnd);
					_viv_jump_ret = 1;
					break;

				case IDCANCEL:
					_viv_jump_ret = 1;
					break;
			}
			
			break;
		
		case WM_SIZE:
			_viv_jumpto_on_size(hwnd);
			break;

		case WM_CLOSE:
			_viv_jump_ret = 1;
			return TRUE;
	    
		case WM_DESTROY:
			_viv_nav_item_free_all();
			break;
	}
	
	return FALSE;
}

static void _viv_show_jumpto(void)
{
	HWND dialog_hwnd;
	
	_viv_jump_ret = 0;
	
	dialog_hwnd = CreateDialog(os_hinstance,MAKEINTRESOURCE(IDD_JUMPTO),_viv_hwnd,_viv_jumpto_proc);
	
	if (dialog_hwnd)
	{
		ShowWindow(dialog_hwnd,SW_SHOW);
		EnableWindow(_viv_hwnd,FALSE);

		while(!_viv_jump_ret)
		{
			MSG msg;
			
			if (!GetMessageW(&msg,NULL,0,0))
			{
				break;
			}
			
			if ((msg.hwnd == dialog_hwnd) || (IsChild(dialog_hwnd,msg.hwnd)))
			{
				switch (msg.message)
				{
					case WM_MOUSEWHEEL:
						
						SendMessage(GetDlgItem(dialog_hwnd,IDC_JUMPTO_LIST),WM_MOUSEWHEEL,msg.wParam,msg.lParam);
						continue;
						
					case WM_SYSKEYDOWN:
					case WM_KEYDOWN:
					
						if (msg.hwnd == GetDlgItem(dialog_hwnd,IDC_JUMPTO_EDIT))
						{
							int key_flags;
							int vk;
							
							key_flags = _viv_get_current_key_mod_flags();
							vk = msg.wParam;
							
							switch(vk)
							{
								case VK_UP:
								case VK_DOWN:
								case VK_NEXT:
								case VK_PRIOR:
									
									
									{
										int count;
										int index;

										// msg->hwnd = GetDlgItem(dialog_hwnd,IDC_JUMPTO_LIST);
										
										index = -1;
										count = ListBox_GetCount(GetDlgItem(dialog_hwnd,IDC_JUMPTO_LIST));
										
										if (count)
										{
											switch (msg.wParam)
											{
												case VK_DOWN:
												case VK_NEXT:
													index = 0;
													break;
													
												default:
													index = count - 1;
													break;
											}
										}

										if (index != -1)
										{
											ListBox_SetCurSel(GetDlgItem(dialog_hwnd,IDC_JUMPTO_LIST),index);
										}

										SetFocus(GetDlgItem(dialog_hwnd,IDC_JUMPTO_LIST));					
									}
									
//									SendMessage(GetDlgItem(dialog_hwnd,IDC_JUMPTO_LIST),msg.message,msg.wParam,msg.lParam);

									//SetFocus(GetDlgItem(dialog_hwnd,IDC_JUMPTO_LIST));					
									
									continue;
							}
						}
						
						break;
							
				}
			}
			
			if (!IsDialogMessageW(dialog_hwnd,&msg))
			{
				TranslateMessage(&msg);
				DispatchMessageW(&msg);
			}
		}
		
		EnableWindow(_viv_hwnd,TRUE);
		DestroyWindow(dialog_hwnd);
	}
}

static void _viv_nav_item_free_all(void)
{
	if (_viv_nav_items)
	{
		int i;
		
		for(i=0;i<_viv_nav_item_count;i++)
		{
			mem_free(_viv_nav_items[i]);
		}
		
		mem_free(_viv_nav_items);

		__viv_nav_item_start = 0;
		_viv_nav_item_last = 0;
		_viv_nav_items = 0;
		_viv_nav_item_count = 0;
	}
}

static void _viv_nav_item_add(WIN32_FIND_DATA *fd)
{
	_viv_nav_item_t *navitem;
	
	navitem = mem_alloc(sizeof(_viv_nav_item_t));
	
	os_copy_memory(&navitem->fd,fd,sizeof(WIN32_FIND_DATA));

	if (__viv_nav_item_start)
	{
		_viv_nav_item_last->next = navitem;
	}
	else
	{
		__viv_nav_item_start = navitem;
	}
	
	navitem->next = 0;
	_viv_nav_item_last = navitem;
	_viv_nav_item_count++;				
}

static int _viv_nav_compare(const _viv_nav_item_t *a,const _viv_nav_item_t *b)
{
	return _viv_fd_compare_name(&a->fd,&b->fd);
}

static INT_PTR CALLBACK _viv_search_everything_proc(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam)
{
	if (msg == WM_INITDIALOG) { l10n_dialog(hwnd); }

	switch(msg)
	{
		case WM_INITDIALOG:
		{
			wchar_t caption_wbuf[STRING_SIZE];
			
			os_center_dialog(hwnd);
			
			SetWindowLongPtr(hwnd,GWLP_USERDATA,lParam);
			
			string_copy_utf8(caption_wbuf,lParam ? l10n_text("Add Everything Search") : l10n_text("Load Everything Search"));
			SetWindowText(hwnd,caption_wbuf);
			
			return TRUE;
		}
		
		case WM_COMMAND:
		
			switch(LOWORD(wParam))
			{
				case IDOK:
				{
					wchar_t search_wbuf[STRING_SIZE];
					
					GetDlgItemText(hwnd,IDC_EVERYTHING_EDIT,search_wbuf,STRING_SIZE);
					
					if (_viv_send_everything_search(hwnd,GetWindowLongPtr(hwnd,GWLP_USERDATA),IsDlgButtonChecked(hwnd,IDC_SEARCH_EVERYTHING_RANDOM) == BST_CHECKED,search_wbuf))
					{
						EndDialog(hwnd,0);
					}
					
					break;
				}
					
				case IDCANCEL:
					EndDialog(hwnd,0);
					break;
			}

			break;
	}
	
	return FALSE;
}

static void _viv_search_everything(int add)
{
	DialogBoxParam(os_hinstance,MAKEINTRESOURCE(IDD_EVERYTHING),_viv_hwnd,_viv_search_everything_proc,add);
}

static int _viv_send_everything_search(HWND hwnd,int add,int randomize,const wchar_t *search)
{
	if (randomize)
	{	
		// add is ignored in this case.
		_viv_random = string_alloc(search);

		_viv_random_tot_results = 0xffffffff;

		_viv_playlist_clearall();

		{
			LARGE_INTEGER counter;
			
			QueryPerformanceCounter(&counter);
			
			srand(counter.LowPart);
		}
									
		_viv_home(0,0);
		
		return 1;
	}
	else
	{
		HWND everything_hwnd;
		
		if (_viv_random)
		{
			mem_free(_viv_random);
			
			_viv_random = 0;
		}
		
		everything_hwnd = FindWindowA(EVERYTHING_IPC_WNDCLASSA,0);
		
		if (everything_hwnd)
		{
			EVERYTHING_IPC_QUERY2 *q;
			COPYDATASTRUCT cds;
			DWORD size;
			wchar_t new_search[STRING_SIZE];
			
			string_copy_utf8(new_search,"ext:bmp;gif;ico;jpeg;jpg;png;tif;tiff;webp <");
			string_cat(new_search,search);
			string_cat_utf8(new_search,">");

			size = (DWORD)(sizeof(EVERYTHING_IPC_QUERY2) + (string_length(new_search) + 1) * sizeof(wchar_t));
			
			_viv_everything_request_flags = EVERYTHING_IPC_QUERY2_REQUEST_FULL_PATH_AND_NAME; 
					
			if (SendMessage(everything_hwnd,EVERYTHING_WM_IPC,EVERYTHING_IPC_IS_FILE_INFO_INDEXED,EVERYTHING_IPC_FILE_INFO_FILE_SIZE))
			{
				_viv_everything_request_flags |= EVERYTHING_IPC_QUERY2_REQUEST_SIZE | EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED; 
			}
			
			if (SendMessage(everything_hwnd,EVERYTHING_WM_IPC,EVERYTHING_IPC_IS_FILE_INFO_INDEXED,EVERYTHING_IPC_FILE_INFO_DATE_MODIFIED))
			{
				_viv_everything_request_flags |= EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED; 
			}
			
			if (SendMessage(everything_hwnd,EVERYTHING_WM_IPC,EVERYTHING_IPC_IS_FILE_INFO_INDEXED,EVERYTHING_IPC_FILE_INFO_DATE_CREATED))
			{
				_viv_everything_request_flags |= EVERYTHING_IPC_QUERY2_REQUEST_DATE_CREATED; 
			}
			
			q = mem_alloc(size);
			
			q->reply_hwnd = (DWORD)_viv_hwnd;
			q->reply_copydata_message = add ? _VIV_COPYDATA_ADD_EVERYTHING_SEARCH : _VIV_COPYDATA_OPEN_EVERYTHING_SEARCH;
			q->search_flags = 0;
			q->offset = 0;
			q->max_results = EVERYTHING_IPC_ALLRESULTS;
			q->request_flags = _viv_everything_request_flags;
			
			q->sort_type = EVERYTHING_IPC_SORT_NAME_ASCENDING;
			os_copy_memory(q+1,new_search,(string_length(new_search) + 1) * sizeof(wchar_t));
			
			cds.dwData = EVERYTHING_IPC_COPYDATA_QUERY2;
			cds.cbData = size;
			cds.lpData = q;
			
			SendMessage(everything_hwnd,WM_COPYDATA,(WPARAM)_viv_hwnd,(LPARAM)&cds);
			
			mem_free(q);
			
			return 1;
		}
		else
		{
			wchar_t *text_wbuf;
			wchar_t caption_wbuf[STRING_SIZE];
			
			text_wbuf = string_alloc_utf8(l10n_text("Everything not available"));
				
			string_copy_utf8(caption_wbuf,"fyto");

			// MB_ICONQUESTION avoids the messagebeep.
			MessageBox(hwnd,text_wbuf,caption_wbuf,MB_OK|MB_ICONERROR);
				
			mem_free(text_wbuf);
			
			return 0;
		}
	}
}

static void _viv_add_current_path_to_playlist(void)
{
	WIN32_FIND_DATA fd;
	HANDLE h;
	wchar_t search_wbuf[STRING_SIZE];
	wchar_t path_wbuf[STRING_SIZE];

	string_get_path_part(path_wbuf,_viv_current_fd->cFileName);

	string_copy(search_wbuf,path_wbuf);
	string_cat_utf8(search_wbuf,(const utf8_t *)"\\*.*");

	h = FindFirstFile(search_wbuf,&fd);
	if (h != INVALID_HANDLE_VALUE)
	{
		for(;;)
		{
			if (_viv_is_valid_filename(&fd))
			{
				_viv_playlist_t *d;
				
				string_path_combine(search_wbuf,path_wbuf,fd.cFileName);
				string_copy(fd.cFileName,search_wbuf);
				
				d = _viv_playlist_add(&fd);
				
				if (string_compare(fd.cFileName,_viv_current_fd->cFileName) == 0)
				{
					// copy back the FD ID.
					// so when we get the next image we get the next image from the current image instead of the home image.
					_viv_current_fd->dwReserved0 = d->fd.dwReserved0;
					_viv_current_fd->dwReserved1 = d->fd.dwReserved1;
				}
			}
			
			if (!FindNextFile(h,&fd)) break;
		}

		FindClose(h);
	}
}

static int _viv_playlist_shuffle_index_from_fd(const WIN32_FIND_DATA *fd)
{
	int index;

	if (_viv_playlist_shuffle_indexes)
	{
		for(index=0;index < _viv_playlist_count;index++)
		{
			if (_viv_playlist_shuffle_indexes[index]->fd.dwReserved0 == fd->dwReserved0)
			{
				if (_viv_playlist_shuffle_indexes[index]->fd.dwReserved1 == fd->dwReserved1)
				{
					return index;
				}
			}
		}
	}
	
	return -1;
}

static _viv_playlist_t *_viv_playlist_from_fd(const WIN32_FIND_DATA *fd)
{
	_viv_playlist_t *d;
	
	d = _viv_playlist_start;
	while(d)
	{
		if (d->fd.dwReserved0 == fd->dwReserved0)
		{
			if (d->fd.dwReserved1 == fd->dwReserved1)
			{
				return d;
			}
		}
		
		d = d->next;
	}

	return 0;
}

static void _viv_do_initial_shuffle(void)
{
	// if we don't have a playlist, but we have a current image, add the current path to the playlist and shuffle it.
	if (config_shuffle)
	{
		if ((!_viv_playlist_start) && (*_viv_current_fd->cFileName))
		{
			_viv_add_current_path_to_playlist();
			
			// shuffle_playlist
			_viv_shuffle_playlist();
		}
		else
		if ((_viv_playlist_start) && (!_viv_playlist_shuffle_indexes))
		{
			// shuffle_playlist
			_viv_shuffle_playlist();
		}
	}
}

static void _viv_update_1to1_scroll(int x,int y)
{
	int cursor_x;
	int cursor_y;
	int rx;
	int ry;
	int rw;
	int rh;
	int old_rw;
	int old_rh;
	int old_cursor_px;
	int old_cursor_py;
	int wide;
	int high;
	RECT rect;
	POINT pt;
	__int64 new_cursor_x;
	__int64 new_cursor_y;
	int zoom_backup;
	int backup_1to1;
			
	_viv_viewport_rect(&rect);

	wide = rect.right - rect.left;
	high = rect.bottom - rect.top;
	
	pt.x = x ;
	pt.y = y;
	
	cursor_x = pt.x; 
	cursor_y = pt.y;

	zoom_backup = _viv_zoom_pos;
	backup_1to1 = _viv_1to1;
	_viv_zoom_pos = 0;
	_viv_1to1 = 0;
	_viv_doing = _VIV_DOING_NOTHING;
	_viv_get_render_size(&old_rw,&old_rh);
	_viv_doing = _VIV_DOING_1TO1SCROLL;
	_viv_zoom_pos = zoom_backup;
	_viv_1to1 = backup_1to1;

	rx = (wide / 2) - (old_rw / 2);
	ry = (high / 2) - (old_rh / 2);
	
	old_cursor_px = (cursor_x - rx);
	old_cursor_py = (cursor_y - ry);

	_viv_get_render_size(&rw,&rh);

	if (old_rw)
	{
		new_cursor_x = ((__int64)old_cursor_px * (__int64)rw) / (__int64)old_rw;
	}
	else
	{
		new_cursor_x = 0;
	}
	
	if (old_rh)
	{
		new_cursor_y = ((__int64)old_cursor_py * (__int64)rh) / (__int64)old_rh;
	}
	else
	{
		new_cursor_y = 0;
	}

	_viv_view_set((wide / 2) - (rw / 2) - cursor_x + new_cursor_x,(high / 2) - (rh / 2) - cursor_y + new_cursor_y,1);

	InvalidateRect(_viv_hwnd,0,FALSE);
}

// #define PHOTO_ORIENTATION_NORMAL            1u
// #define PHOTO_ORIENTATION_FLIPHORIZONTAL    2u
// #define PHOTO_ORIENTATION_ROTATE180         3u
// #define PHOTO_ORIENTATION_FLIPVERTICAL      4u
// #define PHOTO_ORIENTATION_TRANSPOSE         5u
// #define PHOTO_ORIENTATION_ROTATE270         6u
// #define PHOTO_ORIENTATION_TRANSVERSE        7u
// #define PHOTO_ORIENTATION_ROTATE90          8u
static HBITMAP _viv_orientate_hbitmap(HBITMAP hbitmap,int orientation)
{
	BITMAP bitmap;
	HBITMAP ret_hbitmap;
	
	ret_hbitmap = 0;
	
	if (GetObject(hbitmap,sizeof(BITMAP),&bitmap))
	{
		HDC screen_hdc;
		
		screen_hdc = GetDC(0);
		if (screen_hdc)
		{
			HDC mem_hdc;
			
			mem_hdc = CreateCompatibleDC(screen_hdc);
			if (mem_hdc)
			{
				int ret_wide;
				int ret_high;
				
				ret_wide = bitmap.bmWidth;
				ret_high = bitmap.bmHeight;
				
				switch(orientation)
				{
					case 5: // #define PHOTO_ORIENTATION_TRANSPOSE         5u
					case 6: // #define PHOTO_ORIENTATION_ROTATE270         6u
					case 7: // #define PHOTO_ORIENTATION_TRANSVERSE        7u
					case 8: // #define PHOTO_ORIENTATION_ROTATE90          8u
						
						ret_wide = bitmap.bmHeight;
						ret_high = bitmap.bmWidth;
						
						break;
				}
				
				ret_hbitmap = CreateCompatibleBitmap(screen_hdc,ret_wide,ret_high);
				if (ret_hbitmap)
				{
					int ret;
					DWORD *old_pixels;
					DWORD *new_pixels;
					BITMAPINFOHEADER bi;
					
					ret = 0;
					
					os_zero_memory(&bi,sizeof(BITMAPINFOHEADER));
					bi.biSize = sizeof(BITMAPINFOHEADER);
					bi.biWidth = bitmap.bmWidth;
					bi.biHeight = -bitmap.bmHeight;
					bi.biPlanes = 1;
					bi.biBitCount = 32;
					bi.biCompression = BI_RGB;
										
					old_pixels = mem_alloc(bitmap.bmWidth * bitmap.bmHeight * sizeof(DWORD));
					new_pixels = mem_alloc(ret_wide * ret_high * sizeof(DWORD));
				
					if (GetDIBits(mem_hdc,hbitmap,0,bitmap.bmHeight,old_pixels,(BITMAPINFO *)&bi,DIB_RGB_COLORS))
					{
						int y;

						switch(orientation)
						{
							case 2: // #define PHOTO_ORIENTATION_FLIPHORIZONTAL    2u
							
								for(y=0;y<bitmap.bmHeight;y++)
								{
									int x;
									
									for(x=0;x<bitmap.bmWidth;x++)
									{
										new_pixels[x + (y * ret_wide)] = old_pixels[bitmap.bmWidth - x - 1 + (y * bitmap.bmWidth)];
									}
								}
								
								break;
							
							case 3: // #define PHOTO_ORIENTATION_ROTATE180         3u
							
								for(y=0;y<bitmap.bmHeight;y++)
								{
									int x;
									
									for(x=0;x<bitmap.bmWidth;x++)
									{
										new_pixels[x + (y * ret_wide)] = old_pixels[bitmap.bmWidth - x - 1 + ((bitmap.bmHeight - y - 1) * bitmap.bmWidth)];
									}
								}
								
								break;
								
							case 4: // #define PHOTO_ORIENTATION_FLIPVERTICAL      4u
							
								for(y=0;y<bitmap.bmHeight;y++)
								{
									int x;
									
									for(x=0;x<bitmap.bmWidth;x++)
									{
										new_pixels[x + (y * ret_wide)] = old_pixels[x + ((bitmap.bmHeight - y - 1) * bitmap.bmWidth)];
									}
								}
								
								break;
								
							case 5: // #define PHOTO_ORIENTATION_TRANSPOSE         5u
								
								for (y = 0; y < bitmap.bmWidth; y++)
								{
									int x;
									
									for (x = 0; x < bitmap.bmHeight; x++)
									{
										// Transpose: new(x, y) = old(y, x)
										new_pixels[x + (y * ret_wide)] = old_pixels[y + (x * bitmap.bmWidth)];
									}
								}

								break;
								
							case 6: // #define PHOTO_ORIENTATION_ROTATE270         6u
								
								for(y=0;y<bitmap.bmWidth;y++)
								{
									int x;
									
									for(x=0;x<bitmap.bmHeight;x++)
									{
										new_pixels[x + (y * ret_wide)] = old_pixels[y + ((bitmap.bmHeight-x-1) * bitmap.bmWidth)];
									}
								}		
								
								break;
	
							case 7: // #define PHOTO_ORIENTATION_TRANSVERSE        7u
								
								for (y = 0; y < bitmap.bmWidth; y++)
								{
									int x;
									
									for (x = 0; x < bitmap.bmHeight; x++)
									{
										new_pixels[x + (y * ret_wide)] = old_pixels[(bitmap.bmWidth - 1 - y) + ((bitmap.bmHeight - 1 - x) * bitmap.bmWidth)];
									}
								}

								break;
								
							case 8: // #define PHOTO_ORIENTATION_ROTATE90          8u
							
								for(y=0;y<bitmap.bmWidth;y++)
								{
									int x;
									
									for(x=0;x<bitmap.bmHeight;x++)
									{
										new_pixels[x + (y * ret_wide)] = old_pixels[(bitmap.bmWidth-y-1) + (x * bitmap.bmWidth)];
									}
								}

								break;
						}
						
						os_zero_memory(&bi,sizeof(BITMAPINFOHEADER));
						bi.biSize = sizeof(BITMAPINFOHEADER);
						bi.biWidth = ret_wide;
						bi.biHeight = -ret_high;
						bi.biPlanes = 1;
						bi.biBitCount = 32;
						bi.biCompression = BI_RGB;
						
						if (SetDIBits(mem_hdc,ret_hbitmap,0,ret_high,new_pixels,(BITMAPINFO *)&bi,DIB_RGB_COLORS))
						{
							ret = 1;
						}
					}
					
					if (!ret)
					{
						DeleteObject(ret_hbitmap);
						
						ret_hbitmap = 0;	
					}
					
					mem_free(new_pixels);
					mem_free(old_pixels);
				}
				
				DeleteDC(mem_hdc);
			}
			
			ReleaseDC(0,screen_hdc);
		}
	}
	
	return ret_hbitmap;
}

static void _viv_send_random_everything_search(void)
{
	HWND everything_hwnd;
	
	everything_hwnd = FindWindowA(EVERYTHING_IPC_WNDCLASSA,0);
	
	if (everything_hwnd)
	{
		EVERYTHING_IPC_QUERY2 *q;
		COPYDATASTRUCT cds;
		DWORD size;
		wchar_t new_search[STRING_SIZE];
		
		string_copy_utf8(new_search,"ext:bmp;gif;ico;jpeg;jpg;png;tif;tiff;webp <");
		string_cat(new_search,_viv_random);
		string_cat_utf8(new_search,">");

		size = (DWORD)(sizeof(EVERYTHING_IPC_QUERY2) + (string_length(new_search) + 1) * sizeof(wchar_t));
		
		_viv_everything_request_flags = EVERYTHING_IPC_QUERY2_REQUEST_FULL_PATH_AND_NAME; 
				
		if (SendMessage(everything_hwnd,EVERYTHING_WM_IPC,EVERYTHING_IPC_IS_FILE_INFO_INDEXED,EVERYTHING_IPC_FILE_INFO_FILE_SIZE))
		{
			_viv_everything_request_flags |= EVERYTHING_IPC_QUERY2_REQUEST_SIZE | EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED; 
		}
		
		if (SendMessage(everything_hwnd,EVERYTHING_WM_IPC,EVERYTHING_IPC_IS_FILE_INFO_INDEXED,EVERYTHING_IPC_FILE_INFO_DATE_MODIFIED))
		{
			_viv_everything_request_flags |= EVERYTHING_IPC_QUERY2_REQUEST_DATE_MODIFIED; 
		}
		
		if (SendMessage(everything_hwnd,EVERYTHING_WM_IPC,EVERYTHING_IPC_IS_FILE_INFO_INDEXED,EVERYTHING_IPC_FILE_INFO_DATE_CREATED))
		{
			_viv_everything_request_flags |= EVERYTHING_IPC_QUERY2_REQUEST_DATE_CREATED; 
		}
		
		q = mem_alloc(size);
		
		q->reply_hwnd = (DWORD)_viv_hwnd;
		q->reply_copydata_message = _VIV_COPYDATA_RANDOM_EVERYTHING_SEARCH;
		q->search_flags = 0;
		q->offset = ((rand() * RAND_MAX) + rand()) % _viv_random_tot_results;
		q->max_results = 1;
		q->request_flags = _viv_everything_request_flags;
		
		debug_printf("rand index %d\n",q->offset);
		
		q->sort_type = EVERYTHING_IPC_SORT_NAME_ASCENDING;
		os_copy_memory(q+1,new_search,(string_length(new_search) + 1) * sizeof(wchar_t));
		
		cds.dwData = EVERYTHING_IPC_COPYDATA_QUERY2;
		cds.cbData = size;
		cds.lpData = q;
		
		SendMessage(everything_hwnd,WM_COPYDATA,(WPARAM)_viv_hwnd,(LPARAM)&cds);
		
		mem_free(q);
	}
}

// x,y in screen coords
static void _viv_do_mousewheel_action(int action,int delta,int x,int y)
{
	if (action == 0)
	{
        _viv_request_full_detail(0);
		int cursor_x;
		int cursor_y;
		int rx;
		int ry;
		int rw;
		int rh;
		int old_rw;
		int old_rh;
		int old_cursor_px;
		int old_cursor_py;
		int wide;
		int high;
		RECT rect;
		POINT pt;
		__int64 new_cursor_x;
		__int64 new_cursor_y;
		int old_zoom_pos;
		
		old_zoom_pos = _viv_zoom_pos;
		
		_viv_viewport_rect(&rect);
		wide = rect.right - rect.left;
		high = rect.bottom - rect.top;
		
		pt.x = x;
		pt.y = y;
		
		ScreenToClient(_viv_hwnd,&pt);

		cursor_x = pt.x; 
		cursor_y = pt.y;
	
		_viv_get_render_size(&rw,&rh);
		
/*
		if (_viv_zoom_pos == 1)
		{
			if ((rw < _viv_image_wide) || (rw < _viv_image_wide))
			{
				rw = _viv_image_wide;
				rh = _viv_image_high;
			}
		}
		*/
		rx = (wide / 2) - (rw / 2) - _viv_view_x;
		ry = (high / 2) - (rh / 2) - _viv_view_y;
		
		old_cursor_px = (cursor_x - rx);
		old_cursor_py = (cursor_y - ry);
		old_rw = rw;
		old_rh = rh;
/*
		if (old_cursor_px < 0)
		{
			old_cursor_px = 0;
		}

		if (old_cursor_px > 20 * rw)
		{
			old_cursor_px = 20 * rw;
		}
		
		if (old_cursor_py < 0)
		{
			old_cursor_py = 0;
		}

		if (old_cursor_py > 20 * rh)
		{
			old_cursor_py = 20 * rh;
		}
		*/
		if (_viv_1to1)
		{
			_viv_1to1 = 0;
			
			if (delta > 0)
			{
				for(_viv_zoom_pos = 0;_viv_zoom_pos<_VIV_ZOOM_MAX;_viv_zoom_pos++)
				{
					_viv_get_render_size(&rw,&rh);
					
					if (rw > old_rw)
					{
						break;
					}
				}
			}
			else
			{
				for(_viv_zoom_pos = _VIV_ZOOM_MAX-1;_viv_zoom_pos>=0;_viv_zoom_pos--)
				{
					_viv_get_render_size(&rw,&rh);
					
					if (rw < old_rw)
					{
						break;
					}
				}
			}
		}
		else
		{
			if (delta > 0)
			{
				_viv_zoom_pos++;
			}
			else
			{
				_viv_zoom_pos--;
			}
		}
		
		if (_viv_zoom_pos < 0) _viv_zoom_pos = 0;
		if (_viv_zoom_pos > _VIV_ZOOM_MAX-1) _viv_zoom_pos = _VIV_ZOOM_MAX-1;
		
		if (_viv_zoom_pos != old_zoom_pos)
		{
			_viv_get_render_size(&rw,&rh);
	/*
			if (_viv_zoom_pos == 1)
			{
				if ((rw < _viv_image_wide) || (rw < _viv_image_wide))
				{
					rw = _viv_image_wide;
					rh = _viv_image_high;
				}
			}
	*/
			// 
			// new_cursor_x = 
	//			rx = (wide / 2) - (rw / 2)

	//debug_printf("%d %d\n",(wide / 2) - (rw / 2),(high / 2) - (rh / 2));
	//debug_printf("%d %d\n",old_cursor_px,(old_cursor_px * 100) / old_rw);
						
	//debug_printf("old %d %d new %d %d\n",old_cursor_px,old_cursor_py,(wide / 2) - (rw / 2) - cursor_x + ((old_cursor_px * rw) / old_rw),(high / 2) - (rh / 2) - cursor_y + ((old_cursor_py * rh) / old_rh))		;
	//debug_printf("wide / 2 = %d, rw/2=%d, old_cursor_px * rw=%d\n",wide/2,rw/2,old_cursor_px * rw)		;

			if (old_rw)
			{
				new_cursor_x = ((__int64)old_cursor_px * (__int64)rw) / (__int64)old_rw;
			}
			else
			{
				new_cursor_x = 0;
			}
			
			if (old_rh)
			{
				new_cursor_y = ((__int64)old_cursor_py * (__int64)rh) / (__int64)old_rh;
			}
			else
			{
				new_cursor_y = 0;
			}

			_viv_view_set((wide / 2) - (rw / 2) - cursor_x + new_cursor_x,(high / 2) - (rh / 2) - cursor_y + new_cursor_y,1);
			
			InvalidateRect(_viv_hwnd,0,FALSE);
		}
	}
    else if (action == 1 || action == 2)
    {
        /* Consume only this event. Pulling wheel messages out of the queue
           reorders them across keys, modifiers and direction changes. */
        _viv_wheel_delta += delta;
        if (_viv_wheel_delta > 0)
        {
            int notches = _viv_wheel_delta / WHEEL_DELTA;
            _viv_wheel_delta -= notches * WHEEL_DELTA;
            _viv_wheel_navigation = 1;
            _viv_navigation_batching = 1;
            while (notches-- > 0) _viv_next_manual(action == 1 ? 1 : 0, 0);
            _viv_navigation_batching = 0;
            _viv_wheel_navigation = 0;
            _viv_replay_directory_navigation(TRUE);
        }
        else if (_viv_wheel_delta < 0)
        {
            int notches = (-_viv_wheel_delta) / WHEEL_DELTA;
            _viv_wheel_delta += notches * WHEEL_DELTA;
            _viv_wheel_navigation = 1;
            _viv_navigation_batching = 1;
            while (notches-- > 0) _viv_next_manual(action == 1 ? 0 : 1, 0);
            _viv_navigation_batching = 0;
            _viv_wheel_navigation = 0;
            _viv_replay_directory_navigation(TRUE);
        }
    }
}

void viv_migrate_default_keys(void)
{
    static const struct {
        int previous_command, command;
        DWORD previous_key, key;
    } changes[] = {
        {VIV_ID_SLIDESHOW_PAUSE, VIV_ID_SLIDESHOW_PAUSE, VK_SPACE, 'P'},
        {VIV_ID_ANIMATION_FRAME_STEP, VIV_ID_EDIT_ROTATE_90,
            CONFIG_KEYFLAG_CTRL | VK_RIGHT, CONFIG_KEYFLAG_CTRL | VK_RIGHT},
        {VIV_ID_ANIMATION_FRAME_PREV, VIV_ID_EDIT_ROTATE_270,
            CONFIG_KEYFLAG_CTRL | VK_LEFT, CONFIG_KEYFLAG_CTRL | VK_LEFT},
    };
    int i;
    for (i=0; i<ARRAYSIZE(changes); i++)
    {
        int from = _viv_command_index_from_command_id(changes[i].previous_command);
        int to = _viv_command_index_from_command_id(changes[i].command);
        config_key_t *old = _viv_key_list->start[from];
        config_key_t *current = _viv_key_list->start[to];
        int j, available = 1;

        if (!old || old->next || old->key != changes[i].previous_key)continue;
        if (from != to && current && (current->next || current->key != changes[i].key))continue;

        for (j=0; j<_VIV_COMMAND_COUNT && available; j++)
        {
            config_key_t *entry;
            if (j==from || j==to)continue;
            for (entry=_viv_key_list->start[j]; entry; entry=entry->next)
            {
                if (entry->key == changes[i].key)
                {
                    available = 0;
                    break;
                }
            }
        }
        if (!available)continue;

        _viv_key_clear(_viv_key_list,from);
        if (from==to || !current)_viv_key_add(_viv_key_list,to,changes[i].key);
    }
}

void viv_key_add(int command_index,DWORD keyflags)
{	
	_viv_key_add(_viv_key_list,command_index,keyflags);
}

void viv_key_clear_all(int command_index)
{
	_viv_key_clear(_viv_key_list,command_index);
}

config_key_t *viv_key_get_start(int command_index)
{
	return _viv_key_list->start[command_index];
}

int viv_get_command_count(void)
{
	return _VIV_COMMAND_COUNT;
}

static DWORD _viv_average_pixels(DWORD a, DWORD b, DWORD c, DWORD d)
{
    const DWORD mask = 0x00ff00ff;
    DWORD rb = (a & mask) + (b & mask) + (c & mask) + (d & mask) + 0x00020002;
    DWORD ga = ((a >> 8) & mask) + ((b >> 8) & mask) +
               ((c >> 8) & mask) + ((d >> 8) & mask) + 0x00020002;
    return ((rb >> 2) & mask) | (((ga >> 2) & mask) << 8);
}

#if defined(_M_X64) || defined(__x86_64__)
static __m128i _viv_sum_pixel_pairs(__m128i top, __m128i bottom)
{
    __m128i zero = _mm_setzero_si128();
    __m128i first = _mm_add_epi16(_mm_unpacklo_epi8(top, zero), _mm_unpacklo_epi8(bottom, zero));
    __m128i second = _mm_add_epi16(_mm_unpackhi_epi8(top, zero), _mm_unpackhi_epi8(bottom, zero));
    first = _mm_add_epi16(first, _mm_srli_si128(first, 8));
    second = _mm_add_epi16(second, _mm_srli_si128(second, 8));
    return _mm_unpacklo_epi64(first, second);
}
#endif

static HBITMAP _viv_half_dib(HBITMAP source, int wide, int high, int half_wide, int half_high, BOOL top_down)
{
    DIBSECTION dib;
    HBITMAP bitmap;
    BYTE *pixels;
    int y;
    /* GetObject can report a positive height for a top-down DIB. */
    if (GetObject(source, sizeof(dib), &dib) != sizeof(dib) ||
        dib.dsBm.bmBitsPixel != 32 || !dib.dsBm.bmBits ||
        dib.dsBm.bmWidth != wide || dib.dsBm.bmHeight != high ||
        (!top_down && dib.dsBmih.biHeight != -high) ||
        dib.dsBmih.biCompression != BI_RGB) return NULL;
    bitmap = fyto_image_dib(half_wide, half_high, 32, &pixels);
    if (!bitmap) return NULL;
    GdiFlush();
    for (y = 0; y < half_high; y++)
    {
        const BYTE *bits = (const BYTE *)dib.dsBm.bmBits;
        const DWORD *row = (const DWORD *)(bits + (SIZE_T)(2 * y) * dib.dsBm.bmWidthBytes);
        const DWORD *next = (const DWORD *)(bits + (SIZE_T)min(2 * y + 1, high - 1) * dib.dsBm.bmWidthBytes);
        DWORD *dest = (DWORD *)pixels + (SIZE_T)y * half_wide;
        int x = 0;
#if defined(_M_X64) || defined(__x86_64__)
        const __m128i round = _mm_set1_epi16(2);
        for (; x + 4 <= wide / 2; x += 4)
        {
            const __m128i *top = (const __m128i *)(row + 2 * x);
            const __m128i *bottom = (const __m128i *)(next + 2 * x);
            __m128i first = _viv_sum_pixel_pairs(_mm_loadu_si128(top), _mm_loadu_si128(bottom));
            __m128i second = _viv_sum_pixel_pairs(_mm_loadu_si128(top + 1), _mm_loadu_si128(bottom + 1));
            first = _mm_srli_epi16(_mm_add_epi16(first, round), 2);
            second = _mm_srli_epi16(_mm_add_epi16(second, round), 2);
            _mm_storeu_si128((__m128i *)(dest + x), _mm_packus_epi16(first, second));
        }
#endif
        for (; x < wide / 2; x++)
            dest[x] = _viv_average_pixels(row[2 * x], row[2 * x + 1], next[2 * x], next[2 * x + 1]);
        if (wide & 1)
            dest[x] = _viv_average_pixels(row[2 * x], row[2 * x], next[2 * x], next[2 * x]);
    }
    return bitmap;
}

static HBITMAP _viv_make_half_bitmap(HBITMAP source, int wide, int high, int half_wide, int half_high, BOOL top_down)
{
    HBITMAP bitmap = _viv_half_dib(source, wide, high, half_wide, half_high, top_down);
    HDC screen, src, dest;
    HGDIOBJ previous_src = NULL, previous_dest = NULL;
    BOOL copied = FALSE;
    if (bitmap) return bitmap;
    screen = GetDC(NULL);
    if (!screen) return NULL;
    src = CreateCompatibleDC(screen);
    dest = CreateCompatibleDC(screen);
    bitmap = fyto_image_dib(half_wide, half_high, 32, NULL);
    if (src && dest && bitmap)
    {
        previous_src = SelectObject(src, source);
        previous_dest = SelectObject(dest, bitmap);
        if (previous_src && previous_dest)
        {
            SetStretchBltMode(dest, HALFTONE);
            copied = StretchBlt(dest, 0, 0, half_wide, half_high, src, 0, 0, wide, high, SRCCOPY);
        }
    }
    if (previous_src) SelectObject(src, previous_src);
    if (previous_dest) SelectObject(dest, previous_dest);
    if (src) DeleteDC(src);
    if (dest) DeleteDC(dest);
    ReleaseDC(NULL, screen);
    if (!copied && bitmap)
    {
        DeleteObject(bitmap);
        bitmap = NULL;
    }
    return bitmap;
}

static HBITMAP _viv_get_mipmap(HBITMAP hbitmap,int image_wide,int image_high,int render_wide,int render_high,int *pmip_wide,int *pmip_high,_viv_mipmap_t **out_mip, BOOL top_down)
{
    while (image_wide > 1 || image_high > 1)
    {
        int wide = image_wide / 2 + (image_wide & 1);
        int high = image_high / 2 + (image_high & 1);
        if (wide < render_wide || high < render_high) break;
        if (!*out_mip)
        {
            HBITMAP reduced = _viv_make_half_bitmap(hbitmap, image_wide, image_high, wide, high, top_down);
            if (!reduced) break;
            *out_mip = mem_alloc(sizeof(_viv_mipmap_t));
            (*out_mip)->hbitmap = reduced;
            (*out_mip)->mipmap = NULL;
        }
        hbitmap = (*out_mip)->hbitmap;
        top_down = TRUE;
        image_wide = wide;
        image_high = high;
        out_mip = &(*out_mip)->mipmap;
    }

    *pmip_wide = image_wide;
    *pmip_high = image_high;
    return hbitmap;
}

#ifdef _MSC_VER
static int __cdecl _viv_directory_compare(void *context, const void *a, const void *b)
{
    const _viv_directory_t *directory = context;
    return _viv_fd_compare_order(a, b, directory->sort, directory->ascending);
}
#else
static int _viv_directory_compare_names(const void *a, const void *b)
{
    return _viv_fd_compare_name(a, b);
}
#endif

static const WIN32_FIND_DATA *_viv_directory_next_sorted(const _viv_directory_t *directory,
    const WIN32_FIND_DATA *current, int prev, BOOL wrap)
{
    size_t first = 0, last = directory->count;
    BOOL backwards = prev != 0;
    if (!directory->count) return NULL;

    while (first < last)
    {
        size_t middle = first + (last - first) / 2;
        int order = _viv_fd_compare_order(&directory->files[middle], current,
            directory->sort, directory->ascending);
        if (order < 0 || (!backwards && order == 0)) first = middle + 1;
        else last = middle;
    }
    if (backwards)
    {
        if (first) return &directory->files[first - 1];
        return wrap ? &directory->files[directory->count - 1] : NULL;
    }
    if (first < directory->count) return &directory->files[first];
    return wrap ? &directory->files[0] : NULL;
}

static BOOL _viv_directory_changed(const _viv_directory_t *directory)
{
    if (directory->changes != INVALID_HANDLE_VALUE)
        return WaitForSingleObject(directory->changes, 0) != WAIT_TIMEOUT;
    return GetTickCount() - directory->completed_at >= 750;
}

static BOOL _viv_cached_directory_next(const WIN32_FIND_DATA *current, int prev, BOOL wrap, WIN32_FIND_DATA *next, BOOL fresh)
{
    _viv_directory_t *directory = _viv_directory_cache;
    const WIN32_FIND_DATA *best = NULL, *first = NULL;
    WIN32_FIND_DATA leaf;
    wchar_t folder[STRING_SIZE], path[STRING_SIZE];
    size_t i;
    int direction = prev ? -1 : 1;
    if (!directory || !directory->ready || !*current->cFileName) return FALSE;
    string_get_path_part(folder, current->cFileName);
    if (string_compare(folder, directory->folder) != 0) return FALSE;
    if (_viv_directory_changed(directory))
    {
        // A rescan supplies fresh size and write times before any cached image is reused.
        return FALSE;
    }

    leaf = *current;
    string_copy(leaf.cFileName, string_get_filename_part(current->cFileName));
    leaf.dwReserved0 = leaf.dwReserved1 = 0;
    if (directory->limited)
    {
        if (!_viv_same_image(&leaf, &directory->origin) || directory->sort != config_nav_sort ||
            directory->ascending != config_nav_sort_ascending) return FALSE;
        best = prev ? &directory->before : &directory->after;
        if (!*best->cFileName && wrap) best = prev ? &directory->last : &directory->first;
        if (!*best->cFileName) best = NULL;
    }
    else if (directory->sort == config_nav_sort && directory->ascending == config_nav_sort_ascending)
        best = _viv_directory_next_sorted(directory, &leaf, prev, wrap);
    else if ((directory->sort == CONFIG_NAV_SORT_NAME || directory->sort == CONFIG_NAV_SORT_FULL_PATH_AND_FILENAME) &&
             (config_nav_sort == CONFIG_NAV_SORT_NAME || config_nav_sort == CONFIG_NAV_SORT_FULL_PATH_AND_FILENAME))
        best = _viv_directory_next_sorted(directory, &leaf,
            (prev != 0) != (directory->ascending != config_nav_sort_ascending), wrap);
    else
    {
#ifdef _MSC_VER
        _viv_schedule_directory_scan();
#endif
        for (i = 0; i < directory->count; ++i)
        {
            const WIN32_FIND_DATA *file = &directory->files[i];
            if (string_compare(file->cFileName, leaf.cFileName) == 0) continue;
            if (_viv_fd_compare(file, &leaf) * direction > 0 &&
                (!best || _viv_fd_compare(file, best) * direction < 0)) best = file;
        }
        if (!best && wrap)
        {
            for (i = 0; i < directory->count; ++i)
            {
                const WIN32_FIND_DATA *file = &directory->files[i];
                if (string_compare(file->cFileName, leaf.cFileName) != 0 &&
                    (!first || _viv_fd_compare(file, first) * direction < 0)) first = file;
            }
            best = first;
        }
    }
    next->cFileName[0] = 0;
    if (best && string_compare(best->cFileName, leaf.cFileName) != 0)
    {
        *next = *best;
        string_path_combine(path, folder, best->cFileName);
        string_copy(next->cFileName, path);
    }
    return TRUE;
}

static void _viv_record_directory_neighbor(_viv_directory_t *scan, const WIN32_FIND_DATA *file)
{
    int order = _viv_fd_compare_order(file, &scan->origin, scan->sort, scan->ascending);
    if (!order) return;
    if (order < 0 && (!*scan->before.cFileName ||
        _viv_fd_compare_order(file, &scan->before, scan->sort, scan->ascending) > 0)) scan->before = *file;
    if (order > 0 && (!*scan->after.cFileName ||
        _viv_fd_compare_order(file, &scan->after, scan->sort, scan->ascending) < 0)) scan->after = *file;
    if (!*scan->first.cFileName ||
        _viv_fd_compare_order(file, &scan->first, scan->sort, scan->ascending) < 0) scan->first = *file;
    if (!*scan->last.cFileName ||
        _viv_fd_compare_order(file, &scan->last, scan->sort, scan->ascending) > 0) scan->last = *file;
}

static DWORD WINAPI _viv_scan_directory(void *arg)
{
    _viv_directory_t *scan = arg;
    WIN32_FIND_DATA fd;
    HANDLE search;
    wchar_t pattern[STRING_SIZE];
    size_t capacity = 0;

    string_copy(pattern, scan->folder);
    string_cat_utf8(pattern, (const utf8_t *)"\\*.*");
    search = INVALID_HANDLE_VALUE;
    if (!InterlockedCompareExchange(&scan->cancelled, 0, 0))
        search = FindFirstFileExW(pattern, FindExInfoBasic, &fd, FindExSearchNameMatch, NULL, FIND_FIRST_EX_LARGE_FETCH);
    if (search == INVALID_HANDLE_VALUE && !InterlockedCompareExchange(&scan->cancelled, 0, 0))
        search = FindFirstFileW(pattern, &fd);
    if (search != INVALID_HANDLE_VALUE)
    {
        for (;;)
        {
            if (InterlockedCompareExchange(&scan->cancelled, 0, 0)) break;
            if (_viv_is_valid_filename(&fd))
            {
                fd.dwReserved0 = fd.dwReserved1 = 0;
                if (!scan->limited && scan->count == capacity)
                {
                    size_t wanted = capacity ? capacity * 2 : 256;
                    WIN32_FIND_DATA *files = wanted <= 65536
                        ? realloc(scan->files, wanted * sizeof(*files)) : NULL;
                    if (files)
                    {
                        scan->files = files;
                        capacity = wanted;
                    }
                    else
                    {
                        size_t i;
                        scan->limited = TRUE;
                        for (i = 0; i < scan->count; ++i)
                            _viv_record_directory_neighbor(scan, &scan->files[i]);
                        free(scan->files);
                        scan->files = NULL;
                        scan->count = 0;
                    }
                }
                if (scan->limited) _viv_record_directory_neighbor(scan, &fd);
                else scan->files[scan->count++] = fd;
            }
            if (!FindNextFileW(search, &fd))
            {
                scan->ready = GetLastError() == ERROR_NO_MORE_FILES;
                break;
            }
        }
        FindClose(search);
    }
    else if (GetLastError() == ERROR_FILE_NOT_FOUND)
        scan->ready = TRUE;
    if (!scan->ready)
    {
        free(scan->files);
        scan->files = NULL;
        scan->count = 0;
    }
    if (scan->ready && scan->count > 1)
    {
#ifdef _MSC_VER
        qsort_s(scan->files, scan->count, sizeof(*scan->files), _viv_directory_compare, scan);
#else
        qsort(scan->files, scan->count, sizeof(*scan->files), _viv_directory_compare_names);
        scan->sort = CONFIG_NAV_SORT_NAME;
        scan->ascending = TRUE;
#endif
    }
    scan->completed_at = GetTickCount();
    PostMessageW(scan->hwnd, FYTO_DIRECTORY_READY, 0, 0);
    return 0;
}

static void _viv_schedule_directory_scan(void)
{
    wchar_t folder[STRING_SIZE];
    _viv_directory_t *scan;
    const WIN32_FIND_DATA *current = _viv_current_fd;
    if ((!config_preload_next && !_viv_directory_step_count) ||
        _viv_playlist_start || _viv_random || !*current->cFileName) return;
    string_get_path_part(folder, current->cFileName);
    if (_viv_directory_scan)
    {
        if (string_compare(folder, _viv_directory_scan->folder) != 0)
        {
            InterlockedExchange(&_viv_directory_scan->cancelled, 1);
            _viv_cancel_thread_io(_viv_directory_scan->thread);
        }
        return;
    }

    if (_viv_directory_cache && string_compare(folder, _viv_directory_cache->folder) == 0 &&
        _viv_directory_cache->ready && !_viv_directory_changed(_viv_directory_cache))
    {
        const _viv_directory_t *cached = _viv_directory_cache;
        BOOL same_order = cached->sort == config_nav_sort && cached->ascending == config_nav_sort_ascending;
        if (!cached->limited && same_order) return;
#ifndef _MSC_VER
        if (!cached->limited) return;
#endif
        if (cached->limited && same_order && !_viv_directory_step_count) return;
    }

    scan = mem_alloc(sizeof(*scan));
    ZeroMemory(scan, sizeof(*scan));
    scan->hwnd = _viv_hwnd;
    scan->sort = config_nav_sort;
    scan->ascending = config_nav_sort_ascending;
    scan->origin = *current;
    string_copy(scan->origin.cFileName, string_get_filename_part(current->cFileName));
    scan->origin.dwReserved0 = scan->origin.dwReserved1 = 0;
    string_copy(scan->folder, folder);
    /* A watch initiated by the short-lived scan thread becomes signalled
       when that thread exits, even without a file change. Initiate it on the
       application's long-lived thread; the snapshot continues to own/close it. */
    scan->changes = FindFirstChangeNotificationW(scan->folder, FALSE,
        FILE_NOTIFY_CHANGE_FILE_NAME | FILE_NOTIFY_CHANGE_SIZE |
        FILE_NOTIFY_CHANGE_LAST_WRITE | FILE_NOTIFY_CHANGE_CREATION);
    scan->thread = CreateThread(NULL, 0, _viv_scan_directory, scan, 0, NULL);
    if (!scan->thread)
    {
        _viv_free_directory(scan);
        _viv_directory_step_count = 0;
        return;
    }
    _viv_directory_scan = scan;
    SetThreadPriority(scan->thread, THREAD_PRIORITY_BELOW_NORMAL);
}

static void _viv_finish_directory_navigation(void)
{
    if (!_viv_navigation_in_flight) return;
    if (!_viv_same_image(_viv_frame_fd, &_viv_requested_fd) &&
        (_viv_load_image_next_fd || (_viv_active_load && !_viv_load_image_terminate &&
         _viv_same_image(_viv_load_fd, &_viv_requested_fd)))) return;

    _viv_navigation_in_flight = 0;
    if (_viv_directory_step_count) PostMessageW(_viv_hwnd, FYTO_NAVIGATION_CONTINUE, 0, 0);
}

static void _viv_replay_directory_navigation(BOOL fresh)
{
    while (_viv_directory_step_count && !_viv_navigation_in_flight)
    {
        WIN32_FIND_DATA next;
        BYTE step = _viv_directory_steps[0];
        int prev = (step & FYTO_NAV_PREVIOUS) != 0;
        BOOL playlist = _viv_playlist_start != NULL;

        if (!playlist && _viv_directory_step_count > 1)
        {
            /* Rapid presses queue up while an image loads, and only the last
               one is ever looked at: walk the cached listing to the final
               image and open that once, instead of decoding every image in
               between. The steps are consumed in order, so the net offset is
               kept - ten presses still move ten images - and a reversal in the
               queue simply walks back. */
            WIN32_FIND_DATA walk = _viv_requested_fd, hop;
            BYTE last_step = step;
            int last_prev = prev;
            unsigned moved = 0, i;
            for (i = 0; i < _viv_directory_step_count; i++)
            {
                BYTE queued = _viv_directory_steps[i];
                if (!_viv_cached_directory_next(&walk, (queued & FYTO_NAV_PREVIOUS) != 0,
                    (queued & FYTO_NAV_WRAP) != 0, &hop, fresh)) break;
                if (!*hop.cFileName) break; /* end of the list without wrap */
                walk = hop;
                last_step = queued;
                last_prev = (queued & FYTO_NAV_PREVIOUS) != 0;
                moved = i + 1;
            }
            if (moved)
            {
                _viv_directory_step_count -= moved;
                memmove(_viv_directory_steps, _viv_directory_steps + moved, _viv_directory_step_count);
                _viv_last_is_prev = last_prev;
                _viv_navigation_in_flight = last_step;
                _viv_dispatching_navigation = TRUE;
                _viv_open(&walk, 0);
                _viv_dispatching_navigation = FALSE;
                _viv_finish_directory_navigation();
                return;
            }
        }

        if (!playlist && !_viv_cached_directory_next(&_viv_requested_fd, prev,
            (step & FYTO_NAV_WRAP) != 0, &next, fresh))
        {
            _viv_schedule_directory_scan();
            return;
        }

        --_viv_directory_step_count;
        memmove(_viv_directory_steps, _viv_directory_steps + 1, _viv_directory_step_count);
        _viv_last_is_prev = prev;
        if (!playlist && !*next.cFileName) continue;

        // Advance again only after this image's preview, full frame, or failure reaches the UI.
        _viv_navigation_in_flight = step;
        _viv_dispatching_navigation = TRUE;
        if (playlist)
        {
            int wheel = _viv_wheel_navigation;
            _viv_wheel_navigation = (step & FYTO_NAV_WHEEL) != 0;
            _viv_next(prev, 1, 0, 0);
            _viv_wheel_navigation = wheel;
        }
        else
            _viv_open(&next, 0);
        _viv_dispatching_navigation = FALSE;
        _viv_finish_directory_navigation();
        return;
    }
}

static void _viv_next_manual(int prev, int repeat)
{
    if (_viv_load_is_preload || _viv_preview.hbitmap) repeat = 0;
    if (_viv_random || !*_viv_current_fd->cFileName)
    {
        _viv_next(prev, 1, 0, repeat);
        return;
    }
    /* Selection advances from the requested file, independent of which
       decode has reached the screen. An opposite notch never erases input. */
    _viv_navigation_in_flight = 0;
    if (_viv_directory_step_count == ARRAYSIZE(_viv_directory_steps)) return;
    _viv_directory_steps[_viv_directory_step_count++] =
        (prev ? FYTO_NAV_PREVIOUS : 0) | (_viv_wheel_navigation ? FYTO_NAV_WHEEL : FYTO_NAV_WRAP);
    /* The snapshot is usable only while its live directory watch is quiet.
       Changed folders wait for a new listing; unchanged folders retain their
       display cache and need no rescan. */
    if (!_viv_navigation_batching) _viv_replay_directory_navigation(TRUE);
    if (_viv_directory_cache && _viv_directory_changed(_viv_directory_cache))
        _viv_schedule_directory_scan();
    if (_viv_is_slideshow)
    {
        KillTimer(_viv_hwnd, VIV_ID_SLIDESHOW_TIMER);
        SetTimer(_viv_hwnd, VIV_ID_SLIDESHOW_TIMER, config_slideshow_rate, 0);
    }
}

static void _viv_preload_next(void)
{
    WIN32_FIND_DATA next;
    if (!config_preload_next || _viv_active_load || _viv_retired_load || _viv_directory_step_count) return;
    if (!_viv_playlist_start && !_viv_random && *_viv_current_fd->cFileName)
    {
        // A prefetch is speculative, but still needs a valid directory
        // snapshot. A changed folder is rescanned before resolving its next
        // neighbour; cached file size/time alone cannot identify a replacement.
        // The same watch validation applies even
        // while the cache is waiting for its rescan, and let a failed lookup
        // schedule that rescan as before.
        if (_viv_cached_directory_next(_viv_current_fd, _viv_last_is_prev, TRUE, &next, TRUE))
        {
            if (*next.cFileName) _viv_open(&next, 1);
        }
        else
            _viv_schedule_directory_scan();
        return;
    }
    _viv_next(_viv_last_is_prev, 0, 1, 0);
}

// Fit the borderless window to the image, retaining a stable maximum envelope.
static void _viv_remember_manual_size(void)
{
    int rw,rh;
    if(_viv_image_wide<=0 || _viv_image_high<=0){_viv_manual_long_edge=FYTO_DEFAULT_LONG_EDGE;return;}
    _viv_get_render_size(&rw,&rh);
    _viv_manual_long_edge=max(1,max(rw,rh));
}
// Manual sizing stays free until navigation; refitting preserves its image long edge.
static void _viv_fit_image_window(void)
{
    RECT r,target;MONITORINFO mi;HMONITOR monitor;fyto_image_fit_t fit;int bw,bh,x,y,changed;
    if(!_viv_hwnd || fyto_formats_window || (_viv_user_sized_window && !_viv_fit_for_navigation) || _viv_is_fullscreen || _viv_in_sizemove || _viv_changing_frame ||
       _viv_image_wide<=0 || _viv_image_high<=0 ||
       IsZoomed(_viv_hwnd) || IsIconic(_viv_hwnd) || _viv_window_arranged(_viv_hwnd))return;
    GetWindowRect(_viv_hwnd,&r);monitor=MonitorFromWindow(_viv_hwnd,MONITOR_DEFAULTTONEAREST);
    mi.cbSize=sizeof(mi);if(!GetMonitorInfo(monitor,&mi))return;
    changed=monitor!=_viv_fit_monitor || !EqualRect(&mi.rcWork,&_viv_fit_monitor_work);
    if(changed || !_viv_fit_box_wide || !_viv_fit_box_high){
        _viv_fit_box_wide=mi.rcWork.right-mi.rcWork.left;_viv_fit_box_high=mi.rcWork.bottom-mi.rcWork.top;
    }else if(_viv_fit_last_valid &&
        (r.right-r.left!=_viv_fit_last_rect.right-_viv_fit_last_rect.left ||
         r.bottom-r.top!=_viv_fit_last_rect.bottom-_viv_fit_last_rect.top)){
        _viv_fit_box_wide=r.right-r.left;_viv_fit_box_high=r.bottom-r.top;
    }
    _viv_fit_monitor=monitor;_viv_fit_monitor_work=mi.rcWork;
    bw=mi.rcWork.right-mi.rcWork.left;bh=mi.rcWork.bottom-mi.rcWork.top;
    if(_viv_user_sized_window){
        /* Preserve a single image long edge, independent of the next aspect ratio. */
        if(_viv_zoom_pos || _viv_1to1 || _viv_doing==_VIV_DOING_1TO1SCROLL)return;
        if(!_viv_manual_long_edge)_viv_remember_manual_size();
        if(!fyto_long_edge_fit(bw,bh,_viv_image_wide,_viv_image_high,title_height()+_viv_get_status_high(),config_show_exif,
            MulDiv(340,os_logical_high,96),_viv_manual_long_edge,&fit))return;
    }else if(!fyto_default_display_fit(bw,bh,_viv_image_wide,_viv_image_high,title_height()+_viv_get_status_high(),config_show_exif,MulDiv(340,os_logical_high,96),&fit))return;
    x=(r.left+r.right-fit.window_width)/2;y=(r.top+r.bottom-fit.window_height)/2;
    x=max(mi.rcWork.left,min(x,mi.rcWork.right-fit.window_width));y=max(mi.rcWork.top,min(y,mi.rcWork.bottom-fit.window_height));
    SetRect(&target,x,y,x+fit.window_width,y+fit.window_height);
    if(!EqualRect(&r,&target)){
        _viv_fitting_window=1;
        SetWindowPos(_viv_hwnd,NULL,x,y,fit.window_width,fit.window_height,SWP_NOZORDER|SWP_NOACTIVATE);
        _viv_fitting_window=0;
    }
    GetWindowRect(_viv_hwnd,&_viv_fit_last_rect);_viv_fit_last_valid=1;
    InvalidateRect(_viv_hwnd,NULL,FALSE);
}

static BOOL _viv_mode_window_rect(const RECT *original,const RECT *photo,const RECT *work,
    BOOL screen_filling,BOOL standard,RECT *target)
{
    int width,height,area_width,area_height,x,y;
    int work_width=work->right-work->left,work_height=work->bottom-work->top;
    int top_chrome=title_height();
    int bottom_chrome=config_show_status?MulDiv(24,os_logical_high,96):0;
    int chrome_height=top_chrome+bottom_chrome;
    int sidebar_limit=config_show_exif?MulDiv(340,os_logical_high,96):0;
    int photo_width=photo->right-photo->left,photo_height=photo->bottom-photo->top;
    int tolerance=max(2,MulDiv(2,os_logical_high,96));
    BOOL full_frame=_viv_is_fullscreen || IsZoomed(_viv_hwnd);

    if (full_frame)
    {
        RECT viewport=*original;
        if (!_viv_is_fullscreen)IntersectRect(&viewport,original,work);
        area_width=viewport.right-viewport.left;
        area_width-=min(sidebar_limit,area_width/2);
        area_height=viewport.bottom-viewport.top-chrome_height;
        if (area_width<=0 || area_height<=0)return FALSE;
        _viv_render_size_in_area(area_width,area_height,
            _viv_is_fullscreen?config_fullscreen_fill_window:config_fill_window,&width,&height);
        if (width>=area_width-1 && height>=area_height-1)return FALSE;
    }

    if (screen_filling)
    {
        int outer_width=min(work_width,original->right-original->left);
        if (!standard && original->bottom-original->top>=work_height-tolerance)
            outer_width=work_width;
        area_width=outer_width-min(sidebar_limit,outer_width/2);
        area_height=min(work_height,original->bottom-original->top)-chrome_height;
    }
    else
    {
        area_width=min(photo_width,work_width-min(sidebar_limit,work_width/2));
        area_height=min(photo_height,work_height-chrome_height);
    }
    if (area_width<=0 || area_height<=0)return FALSE;

    _viv_render_size_in_area(area_width,area_height,config_fill_window,&width,&height);
    width=min(width,area_width);
    height=min(height,area_height);
    if (width<=0 || height<=0)return FALSE;

    // Position the new image around the old image's center, independent of chrome.
    x=photo->left+(photo_width-width)/2;
    y=photo->top+(photo_height-height)/2-top_chrome;
    width+=min(sidebar_limit,width);
    height+=chrome_height;
    x=max(work->left,min(x,work->right-width));
    y=max(work->top,min(y,work->bottom-height));
    SetRect(target,x,y,x+width,y+height);
    return full_frame || !EqualRect(original,target);
}

static void _viv_set_view_mode(BOOL standard)
{
    RECT original,photo,work,target;
    POINT origin={0,0};
    BYTE was_fitting=_viv_fitting_window;
    BOOL screen_filling=FALSE;
    BOOL refit=(!!config_show_caption!=standard) && !_viv_zoom_pos && !_viv_1to1 &&
        _viv_doing!=_VIV_DOING_1TO1SCROLL && !IsIconic(_viv_hwnd) &&
        _viv_dst_zoom_x_pos==_VIV_DST_ZOOM_ONE && _viv_dst_zoom_y_pos==_VIV_DST_ZOOM_ONE &&
        GetWindowRect(_viv_hwnd,&original) &&
        (_viv_is_fullscreen || IsZoomed(_viv_hwnd) || !_viv_window_arranged(_viv_hwnd)) &&
        fyto_visible_image_rect(&photo) && ClientToScreen(_viv_hwnd,&origin);
    if (refit)
    {
        OffsetRect(&photo,origin.x,origin.y);
        os_MonitorRectFromWindow(_viv_hwnd,0,&work);
        screen_filling=fyto_window_needs_drag_restore(_viv_hwnd);
    }

    config_show_menu=standard;
    config_show_caption=standard;
    config_show_thickframe=standard;
    /* Dimensions belong to the hover overlay; mode changes must not add a
       second information row and shrink the image again. */
    config_show_status=0;
    config_show_controls=0;
    refit=refit && _viv_mode_window_rect(&original,&photo,&work,screen_filling,standard,&target);
    if (refit)_viv_fitting_window=1;
    _viv_update_frame(refit?&target:NULL);
    _viv_fitting_window=was_fitting;

    if (refit)
    {
        if (screen_filling)_viv_user_sized_window=1;
        if (_viv_user_sized_window)_viv_remember_manual_size();
        _viv_fit_last_valid=GetWindowRect(_viv_hwnd,&_viv_fit_last_rect);
    }

}

static void _viv_start_first_frame(void)
{
    _viv_complete_detail_actions();
    BOOL was_deferred = title_deferred;
    title_deferred = TRUE;
    _viv_update_title();
	// draw first frame and start timer.
	_viv_frame_position = 0;
	_viv_frame_looped = 0;
	_viv_animation_timer_tick_start = os_get_tick_count();
	_viv_timer_tick = 0;
	
	if (_viv_frame_count > 1)
	{
		_viv_timer_start();
	}

	_viv_update_src_pixel(1,0);
	_viv_status_update();
	
	if (_viv_doing == _VIV_DOING_1TO1SCROLL)
	{
		POINT pt;
		GetCursorPos(&pt);
		ScreenToClient(_viv_hwnd,&pt);
		
		_viv_update_1to1_scroll(pt.x,pt.y);
	}

	// show cursor.
	_viv_update_show_cursor();

//debug_printf("---\n",_viv_load_image_next_fd);
//debug_printf("_viv_load_image_next_fd %p\n",_viv_load_image_next_fd);
//debug_printf("---\n",_viv_load_image_next_fd);
/*
	if (_viv_load_image_next_fd)
	{
		// load priority paint..
		// we will paint on the 'next next' image we load..
		_viv_low_priority_paint = 1;
		return;
	}
	
	_viv_low_priority_paint = 0;
	InvalidateRect(_viv_hwnd,NULL,FALSE);

	// building mipmaps as needed hangs the UI.
	// this makes rendering lag while holding down right.
	// avoid painting when user is holding down right..
	//
	// because we build the mipmap for the first image in the load thread this is now instant..
	// ok it's still awful, let the next load refresh..
//	if (_viv_load_image_next_fd)
	{
//		UpdateWindow(_viv_hwnd);
	}*/
	
    if(!_viv_is_fullscreen && !IsZoomed(_viv_hwnd) && !IsIconic(_viv_hwnd) && !_viv_window_arranged(_viv_hwnd)) {
        if(!_viv_user_sized_window && config_auto_zoom && config_auto_zoom_type<=3)
            _viv_command(VIV_ID_VIEW_WINDOW_SIZE_50+config_auto_zoom_type);
        _viv_fit_for_navigation=1;
        _viv_fit_image_window();
        _viv_fit_for_navigation=0;
    }

	InvalidateRect(_viv_hwnd,NULL,FALSE);
	UpdateWindow(_viv_hwnd);
    title_deferred = was_deferred;
    if (title_dirty) title_paint(_viv_hwnd);
    _viv_update_exif();
}			

// the preload has completed and we 
// want to set it as the current image.
static void _viv_activate_preload(void)
{
debug_printf("activate preload\n");

	_viv_clear();
	
	_viv_frames = _viv_preload_frames;
	_viv_preload_frames = NULL;
	
	_viv_frame_loaded_count = _viv_preload_frame_loaded_count;
	_viv_preload_frame_loaded_count = 0;
	
	_viv_frame_count = _viv_preload_frame_count;
	_viv_preload_frame_count = 0;
	
	_viv_image_wide = _viv_preload_image_wide;
	_viv_preload_image_wide = 0;
	
	_viv_image_high = _viv_preload_image_high;
	_viv_preload_image_high = 0;

	os_copy_memory(_viv_frame_fd,_viv_preload_fd,sizeof(WIN32_FIND_DATA));
	_viv_start_first_frame();

	_viv_process_pending_clear();

	_viv_clear_preload_frames();
	
	*_viv_preload_fd->cFileName = 0;
}

static void _viv_remember_preview(_viv_preview_t preview)
{
    unsigned i,slot=0,oldest=~0u;
    /* Retain distinct files. A visit ring evicts useful images merely because
       the user traverses the same neighbours repeatedly. */
    for(i=0;i<ARRAYSIZE(_viv_recent_previews);i++){
        if(_viv_recent_previews[i].image.hbitmap &&
            !string_compare(_viv_recent_previews[i].file.cFileName,_viv_frame_fd->cFileName)){
            slot=i;break;
        }
        if(!_viv_recent_previews[i].image.hbitmap){slot=i;oldest=0;}
        else if(oldest && _viv_recent_previews[i].used<oldest){slot=i;oldest=_viv_recent_previews[i].used;}
    }
    if (_viv_recent_previews[slot].image.hbitmap)
        DeleteObject(_viv_recent_previews[slot].image.hbitmap);
    _viv_recent_previews[slot].image = preview;
    _viv_recent_previews[slot].image.defer_detail = TRUE;
    _viv_recent_previews[slot].file = *_viv_frame_fd;
    _viv_recent_previews[slot].used = ++_viv_recent_preview_slot;
    /* Previews sit on top of the frame caches in the same budget; they are the
       cheapest thing to drop, so trim them (never the frames) when the cap is
       already exceeded. */
    while (_viv_cache_footprint() > FYTO_CACHE_TOTAL_BYTES && _viv_cache_evict_one(FALSE))
        ;
    /* Bound the expanded history independently. The global frame budget also
       reserves the current full-resolution frame and its render bitmap; using
       the history cap there can suppress that render and retain the original
       through the next decode. */
    for (;;)
    {
        UINT64 bytes = 0;
        unsigned victim = ARRAYSIZE(_viv_recent_previews), age = ~0u;
        for (i = 0; i < ARRAYSIZE(_viv_recent_previews); ++i)
        {
            _viv_preview_t *image = &_viv_recent_previews[i].image;
            if (!image->hbitmap) continue;
            bytes += (UINT64)image->wide * image->high * 4;
            if (_viv_recent_previews[i].used < age)
            {
                age = _viv_recent_previews[i].used;
                victim = i;
            }
        }
        if (bytes <= FYTO_RECENT_PREVIEW_BYTES || victim == ARRAYSIZE(_viv_recent_previews)) break;
        DeleteObject(_viv_recent_previews[victim].image.hbitmap);
        _viv_recent_previews[victim].image.hbitmap = NULL;
    }

}

// Keep a small, already rendered bitmap when the full image will be freed.
static void _viv_keep_current_preview(void)
{
    _viv_preview_t rendered={0};
    UINT wide = _viv_image_wide, high = _viv_image_high;
    _viv_mipmap_t *mip;
    _viv_mipmap_t *take = NULL;
    HBITMAP hbitmap;
    if (!config_cache_last || _viv_frame_count != 1 || _viv_frame_loaded_count != 1 ||
        !*_viv_frame_fd->cFileName || !_viv_frames) return;

    /* Preserve exactly the pixels that were displayed, not a full original
       plus its mipmap chain. This also avoids a coarse mip being upscaled. */
    if(_viv_render_restore(_viv_frame_fd,&rendered)){
        rendered.defer_detail=TRUE;
        _viv_remember_preview(rendered);
        return;
    }

    /* Keep the frame itself when it already fits the budget. The old loop
       halved unconditionally, so a quarter-scale frame was remembered as a
       750x500 bitmap and every return to that image painted a blurry,
       magnified copy. */
    hbitmap = _viv_frames[0].hbitmap;
    mip = _viv_frames[0].mipmap;
    while ((UINT64)wide * high > FYTO_NEIGHBOR_PIXELS)
    {
        if (!mip || !mip->hbitmap) return;
        wide = wide / 2 + (wide & 1);
        high = high / 2 + (high & 1);
        hbitmap = mip->hbitmap;
        take = mip;
        mip = mip->mipmap;
    }
    if (!hbitmap) return;

    _viv_remember_preview((_viv_preview_t){hbitmap, wide, high, _viv_image_wide, _viv_image_high, FALSE});
    if (take) take->hbitmap = NULL;
    else _viv_frames[0].hbitmap = NULL;
}

// copy the current image to the last image.
static void viv_copy_current_image_to_last_image(void)
{
    if (_viv_preview.hbitmap)
    {
        /* Display previews own browsing history now; do not keep an unrelated
           full-resolution last frame alive underneath them. */
        _viv_clear_last_frames();
        /* Remember what was on screen even when it is not the final image:
           coming back to one of the last few images should not need another
           file read and decode. */
        if (config_cache_last && *_viv_frame_fd->cFileName)
        {
            _viv_remember_preview(_viv_preview);
            _viv_preview.hbitmap = NULL;
        }
        return;
    }
	if (_viv_last_frames)
	{
		_viv_clear_frames(_viv_last_frames,_viv_last_frame_count);
		
		_viv_last_frames = NULL;
		_viv_last_frame_count = 0;
	}

debug_printf("*** Cache LAST : %S\n",_viv_frame_fd->cFileName);

	// only copy if the whole image was loaded.
	// Otherwise we need to reload the whole image again..
	if (config_cache_last)
	{
		if (_viv_frame_count == _viv_frame_loaded_count &&
            _viv_cache_image_fits(_viv_image_wide, _viv_image_high, _viv_frame_count))
		{
			os_copy_memory(_viv_last_fd,_viv_frame_fd,sizeof(WIN32_FIND_DATA));
			
			_viv_last_image_wide = _viv_image_wide; // last image width
			_viv_last_image_high = _viv_image_high ; // last image width
			_viv_last_frame_count = _viv_frame_count; // last image frame count, 1 for static image, > 1 for animation (all frames are loaded)
			_viv_last_frames = _viv_frames;
			
			_viv_image_wide = 0;
			_viv_image_high = 0;
			_viv_frame_count = 0;
			_viv_frames = NULL;
			_viv_frame_fd->cFileName[0] = 0;
		}
        else
            _viv_keep_current_preview();
	}
}

static void _viv_activate_last(void)
{
	WIN32_FIND_DATA old_fd;
	int old_image_wide;
	int old_image_high;
	int old_frame_count;
	_viv_frame_t *old_frames;
	
debug_printf("activate last\n");

	old_frames = NULL;

	// save current image so we can store it in last image later.
	// we can't do it now because we are setting the last image to the current image.
	if (config_cache_last)
	{
		if (_viv_frame_count == _viv_frame_loaded_count &&
            _viv_cache_image_fits(_viv_image_wide, _viv_image_high, _viv_frame_count))
		{
debug_printf("*** Cache LAST2 : %S\n",_viv_frame_fd->cFileName);
		
			os_copy_memory(&old_fd,_viv_frame_fd,sizeof(WIN32_FIND_DATA));
			
			old_image_wide = _viv_image_wide; // last image width
			old_image_high = _viv_image_high ; // last image width
			old_frame_count = _viv_frame_count; // last image frame count, 1 for static image, > 1 for animation (all frames are loaded)
			old_frames = _viv_frames;
			
			_viv_image_wide = 0;
			_viv_image_high = 0;
			_viv_frame_count = 0;
			_viv_frames = NULL;
			_viv_frame_fd->cFileName[0] = 0;
		}
        else
            _viv_keep_current_preview();
	}
	
	os_copy_memory(_viv_current_fd,_viv_last_fd,sizeof(WIN32_FIND_DATA));
	_viv_status_update();
	
	_viv_clear();
	
	_viv_frames = _viv_last_frames;
	os_copy_memory(_viv_frame_fd,_viv_last_fd,sizeof(WIN32_FIND_DATA));
	_viv_last_frames = NULL;
	
	_viv_frame_loaded_count = _viv_last_frame_count;
	_viv_frame_count = _viv_last_frame_count;
	_viv_last_frame_count = 0;
	
	_viv_image_wide = _viv_last_image_wide;
	_viv_last_image_wide = 0;
	
	_viv_image_high = _viv_last_image_high;
	_viv_last_image_high = 0;

	_viv_start_first_frame();

	_viv_process_pending_clear();
	
	if (old_frames)
	{
		os_copy_memory(_viv_last_fd,&old_fd,sizeof(WIN32_FIND_DATA));
		
		_viv_last_image_wide = old_image_wide;
		_viv_last_image_high = old_image_high;
		_viv_last_frame_count = old_frame_count;
		_viv_last_frames = old_frames;
	}
}

static void _viv_clear_last(void)
{
    unsigned i;
    for (i = 0; i < ARRAYSIZE(_viv_recent_previews); ++i)
    {
        if (_viv_recent_previews[i].image.hbitmap)
        {
            DeleteObject(_viv_recent_previews[i].image.hbitmap);
            _viv_recent_previews[i].image.hbitmap = NULL;
        }
    }
    _viv_clear_last_frames();
}

static void _viv_clear_last_frames(void)
{
	if (_viv_last_frames)
	{
		_viv_clear_frames(_viv_last_frames,_viv_last_frame_count);
		
		_viv_last_frames = NULL;
		_viv_last_frame_count = 0;
	}
}

static void _viv_refresh(void)
{
	WIN32_FIND_DATA fd;
	
	os_copy_memory(&fd,_viv_current_fd,sizeof(WIN32_FIND_DATA));

	// clear last cache
	_viv_clear_last();

	/* Refresh means "read the file again": drop the display-size copies too,
	   otherwise the first paint after the reload is the old rendering. */
	_viv_render_cache_clear();

	// clear preload.
	_viv_clear_loading_preload();
	_viv_clear_preload();

	_viv_clear();
	_viv_start_first_frame();
	_viv_process_pending_clear();

	_viv_open(&fd,0);
}

static void _viv_show_cursor(void)
{
	if (_viv_is_hide_cursor_timer)
	{
		KillTimer(_viv_hwnd,VIV_ID_HIDE_CURSOR_TIMER);
	
		_viv_is_hide_cursor_timer = 0;
	}

	if (!_viv_is_cursor_shown)
	{
		ShowCursor(TRUE);
		
		_viv_is_cursor_shown = 1;
	}
}

static void _viv_hide_cursor(void)
{
	if (_viv_is_hide_cursor_timer)
	{
		KillTimer(_viv_hwnd,VIV_ID_HIDE_CURSOR_TIMER);
	
		_viv_is_hide_cursor_timer = 0;
	}

	if (_viv_is_cursor_shown)
	{
		ShowCursor(FALSE);
		
		_viv_is_cursor_shown = 0;
	}
}

static int _viv_should_show_cursor(void)
{
	if (!_viv_in_popup_menu)
	{
		if ((*_viv_current_fd->cFileName) && (!_viv_file_not_found) && (!_viv_load_failed))
		{
			if (GetForegroundWindow() == _viv_hwnd)
			{
				if (_viv_is_mouseover)
				{
					if (!GetCapture())
					{
						if ((_viv_is_fullscreen) || (config_windowed_hide_cursor))
						{
							// if (!((_viv_is_alt) && (_viv_is_tracking_mouse)))
							{
								return 0;
							}
						}
					}
				}
			}
		}
	}
			
	return 1;
}

static void _viv_update_show_cursor(void)
{
	if (_viv_should_show_cursor())
	{
		_viv_show_cursor();
	}
	else
	{
		_viv_start_hide_cursor_timer();
	}
}

static void _viv_start_hide_cursor_timer(void)
{
	if (!_viv_is_hide_cursor_timer)
	{
		SetTimer(_viv_hwnd,VIV_ID_HIDE_CURSOR_TIMER,_VIV_HIDE_CURSOR_DELAY,0);
		
		_viv_is_hide_cursor_timer = 1;
	}
}

static void _viv_get_exe_filename(wchar_t filename[STRING_SIZE])
{
	filename[0] = 0;
	
	GetModuleFileName(0,filename,STRING_SIZE);
	
	// make sure the drive letter is uppercase.
	// launching from .png == d:
	// launching from .exe == D:
	if ((*filename >= 'a') && (*filename <= 'z'))
	{
		if (filename[1] == ':')
		{
			*filename = *filename - 'a' + 'A';
		}
	}
}

// 0 = scroll, 1 = play/pause slideshow, 2 = play/pause animation, 3=zoom in, 4=next, 5=1:1 scroll, 6=move-window
static void _viv_do_left_click_action(int action)
{
	POINT cursor_pt;
	
	GetCursorPos(&cursor_pt);
	
	ScreenToClient(_viv_hwnd,&cursor_pt);

	switch(action)
	{
		case 0: // scroll
		
			if (_viv_doing == _VIV_DOING_NOTHING)
			{
	
				_viv_doing = _VIV_DOING_SCROLL;
				_viv_doing_x = cursor_pt.x;
				_viv_doing_y = cursor_pt.y;
				SetCapture(_viv_hwnd);
			}
			
			break;

		case 1: // play/pause slideshow
			_viv_pause();				
			break;

		case 2: // play/pause animation 
			_viv_animation_pause();
			break;

		case 3: // zoom in
			_viv_zoom_in(0,1,cursor_pt.x,cursor_pt.y);
			break;

		case 4: // next
			_viv_next(0,1,0,0);
			break;
			
		case 5: // 1:1 scroll
		
			if (_viv_doing == _VIV_DOING_NOTHING)
			{
								
				_viv_doing = _VIV_DOING_1TO1SCROLL;

				// really need to see where the cursor is..
//						ShowCursor(FALSE);

				SetCapture(_viv_hwnd);
										
				_viv_update_1to1_scroll(cursor_pt.x,cursor_pt.y);
			}
			
			break;

		case 6: // move-window
		
			{
				RECT rect;
				int wide;
				int high;
				int rw;
				int rh;
				
				_viv_viewport_rect(&rect);
				wide = rect.right - rect.left;
				high = rect.bottom - rect.top;

				_viv_get_render_size(&rw,&rh);

//debug_printf("MOVEWINDOW %d %d\n",rw,wide);
				
				if ((rw > wide) || (rh > high))
				{
					// scroll
					_viv_do_left_click_action(0);
	
					return;
				}
			}
		
			if (_viv_doing == _VIV_DOING_NOTHING)
			{
				if (!_viv_is_fullscreen)
				{
					_viv_start_move_window();
					
					return;
				}
			}
			break;
	}	
}

static void _viv_start_move_window(void)
{
	POINT cursor_pt;
					
	GetCursorPos(&cursor_pt);
    ReleaseCapture();
	SendMessage(_viv_hwnd,WM_NCLBUTTONDOWN,(WPARAM)HTCAPTION,MAKELPARAM(cursor_pt.x,cursor_pt.y));
}

static int _viv_ceil(double x) 
{
    int xi = (int)x;
    
    return (x > (double)xi) ? xi + 1 : xi;
}

static void _viv_center_listbox_item(HWND listbox_hwnd,int item_index)
{
    int item_high;
    
    item_high = ListBox_GetItemHeight(listbox_hwnd,item_index);
    
    if (item_high > 0)
    {
		RECT client_rect;
		int visible_count;
		
		GetClientRect(listbox_hwnd,&client_rect);

		visible_count = (client_rect.bottom - client_rect.top) / item_high;
		
		if (visible_count > 0)
		{
			int new_top;
			int item_count;
			
			item_count = ListBox_GetCount(listbox_hwnd);

			new_top = item_index - (visible_count / 2);
			
			if (new_top < 0)
			{
				new_top = 0;
			}

			if (new_top > item_count - visible_count)
			{
				new_top = item_count - visible_count;
			}
			
			if (new_top < 0)
			{
				new_top = 0;
			}

			ListBox_SetTopIndex(listbox_hwnd,new_top);
		}
	}
}											

// stretch a src-HDC with a selected bitmap to a distination-HDC.
// only stretch the specified clipping region (hopefully small from a scroll)
// this is way faster than StretchBlt as StretchBlt stretches the entire image, ignoring the clipping region.
static void _viv_stretch_blt(HDC dst_hdc,int dst_x,int dst_y,int dst_wide,int dst_high,HDC src_hdc,int src_wide,int src_high,int clip_x,int clip_y,int clip_wide,int clip_high)
{
	// clamp clip rectangle inside dst region
	if (clip_x < dst_x) 
	{
		clip_wide -= (dst_x - clip_x);
		clip_x = dst_x;
	}
	
	if (clip_y < dst_y) 
	{
		clip_high -= (dst_y - clip_y);
		clip_y = dst_y;
	}
	
	if (clip_x + clip_wide > dst_x + dst_wide) 
	{
		clip_wide = (dst_x + dst_wide) - clip_x;
	}
	
	if (clip_y + clip_high > dst_y + dst_high) 
	{
		clip_high = (dst_y + dst_high) - clip_y;
	}

	// something to do?
	if ((dst_wide > 0) && (dst_high > 0) && (clip_wide > 0) && (clip_high > 0))
	{
		int src_clip_x;
		int src_clip_y;
		int src_clip_wide;
		int src_clip_high;
		HDC dst_mem_hdc;
		
		src_clip_x = ((clip_x - dst_x) * (__int64)src_wide) / dst_wide;
		src_clip_y = ((clip_y - dst_y) * (__int64)src_high) / dst_high;
		src_clip_wide = (((clip_wide - 1 + clip_x - dst_x) * (__int64)src_wide) / dst_wide) + 1 - src_clip_x;
		src_clip_high = (((clip_high - 1 + clip_y - dst_y) * (__int64)src_high) / dst_high) + 1 - src_clip_y;
		
	//debug_printf("%d %d %d %d - %d %d %d %d\n",src_clip_x,src_clip_y,src_clip_wide,src_clip_high,clip_x,clip_y,clip_wide,clip_high);
			
		dst_mem_hdc = CreateCompatibleDC(dst_hdc);
		if (dst_mem_hdc)
		{
			HBITMAP dst_hbitmap;

			dst_hbitmap = CreateCompatibleBitmap(dst_hdc,clip_wide,clip_high);
			if (dst_hbitmap)
			{
				HGDIOBJ last_dst_hbitmap;

				last_dst_hbitmap = SelectObject(dst_mem_hdc,dst_hbitmap);
				
				// debug_printf("STRETCH %d %d %d %d - %d %d clip %d %d\n",dst_x-clip_x,dst_y-clip_y,dst_wide,dst_high,src_wide,src_high,clip_wide,clip_high);
//						StretchBlt(dst_hdc,dst_x,dst_y,dst_wide,dst_high,src_hdc,0,0,src_wide,src_high,SRCCOPY);
			
				SetStretchBltMode(dst_mem_hdc,GetStretchBltMode(dst_hdc));
			
				if (_viv_StretchBltStitch(dst_mem_hdc,dst_x-clip_x,dst_y-clip_y,dst_wide,dst_high,src_hdc,0,0,src_wide,src_high,SRCCOPY,0,0,clip_wide,clip_high))
				{
				}
				else
				{
					debug_printf("StretchBlt %d %d %d %d %d %d failed %u",dst_x-clip_x,dst_y-clip_y,dst_wide,dst_high,src_wide,src_high,GetLastError());
				}
				
				if (BitBlt(dst_hdc,clip_x,clip_y,clip_wide,clip_high,dst_mem_hdc,0,0,SRCCOPY))
				{
					
				}
				else
				{
					debug_printf("BitBlt %d %d %d %d failed %u",clip_x,clip_y,clip_wide,clip_high,GetLastError());
				}

				SelectObject(dst_mem_hdc,last_dst_hbitmap);
				
				// Cleanup
				DeleteObject(dst_hbitmap);
			}

			DeleteDC(dst_mem_hdc);
		}
	}
}

// stitch multiple 1024x1024 stretches together.
// required to render images over 32768x32768
// only works if using COLORONCOLOR
static BOOL _viv_StretchBltStitch(HDC hdcDest,int xDest,int yDest,int wDest,int hDest,HDC hdcSrc,int xSrc,int ySrc,int wSrc,int hSrc,DWORD rop,int clip_x,int clip_y,int clip_wide,int clip_high)
{
debug_printf("STRETCHBLT1024 %d %d %d %d SRC %d %d %d %d\n",xDest,yDest,wDest,hDest,xSrc,ySrc,wSrc,hSrc);

	if ((wDest < 32768) && (hDest < 32768) && (wSrc < 32768) && (hSrc < 32768))
	{
		return StretchBlt(hdcDest,xDest,yDest,wDest,hDest,hdcSrc,xSrc,ySrc,wSrc,hSrc,rop);
	}
	else
	if ((wDest>0) && (hDest>0) && (wSrc>0) && (hSrc>0))
	{
		int src_y;
		int src_yrun;
		int dst_y;
		int clip_right;
		int clip_bottom;
		
		dst_y = yDest;
		src_y = ySrc;
		src_yrun = hSrc;
		clip_right = clip_x + clip_wide;
		clip_bottom = clip_y + clip_high;
		
		while(src_yrun)
		{
			int src_high;
			int dst_y2;
			
			if (dst_y >= clip_bottom)
			{
				break;
			}
			
			src_high = src_yrun > _VIV_STRETCH_BLT_STITCH_SIZE ? _VIV_STRETCH_BLT_STITCH_SIZE : src_yrun;

			dst_y2 = (((src_y + src_high) * (__int64)hDest) / hSrc) + yDest;

			if (dst_y2 >= clip_y)
			{
				int src_x;
				int src_xrun;
				int dst_x;
				int dst_high;

				dst_x = xDest;
				dst_high = dst_y2 - dst_y;
				
				src_x = xSrc;
				src_xrun = wSrc;
				
				while(src_xrun)
				{
					int dst_x2;
					int dst_wide;
					int src_wide;
					
					src_wide = src_xrun > _VIV_STRETCH_BLT_STITCH_SIZE ? _VIV_STRETCH_BLT_STITCH_SIZE : src_xrun;
					
					dst_x2 = (((src_x + src_wide) * (__int64)wDest) / wSrc) + xDest;
					
					dst_wide = dst_x2 - dst_x;
					
					if (dst_x >= clip_right)
					{
						break;
					}

					if (dst_x2 > clip_x)
					{
	debug_printf("DST %d %d %d %d SRC %d %d %d %d CLIP %d %d\n",dst_x,dst_y,dst_wide,dst_high,src_x,src_y,src_wide,src_high,dst_x2,clip_x);
						if (!StretchBlt(hdcDest,dst_x,dst_y,dst_wide,dst_high,hdcSrc,src_x,src_y,src_wide,src_high,rop))
						{
							return FALSE;
						}
					}
					
					dst_x = dst_x2;
					src_x += src_wide;
					src_xrun -= src_wide;
				}
			}
			
			dst_y = dst_y2;
			src_y += src_high;
			src_yrun -= src_high;
		}
	}
	
	return TRUE;
}

// get the source pixel coordinate.
// doesn't use mipmaps.
static BOOL _viv_get_src_pixel_pos(int client_x,int client_y,POINT *out_pixel_pt)
{
	RECT client_rect;
	int wide;
	int high;
	int rx;
	int ry;
	int rw;
	int rh;
	
	_viv_viewport_rect(&client_rect);
	wide = client_rect.right - client_rect.left;
	high = client_rect.bottom - client_rect.top;

	if (_viv_frame_count)
	{
		_viv_get_render_size(&rw,&rh);

		rw = (int)(rw * _viv_dst_zoom_values[_viv_dst_zoom_x_pos]);
		rh = (int)(rh * _viv_dst_zoom_values[_viv_dst_zoom_y_pos]);

		rx = (((_viv_dst_pos_x - 250) * (wide*2)) / 1000) - (rw / 2) - _viv_view_x;
		ry = (((_viv_dst_pos_y - 250) * (high*2)) / 1000) - (rh / 2) - _viv_view_y;
		
		if ((rw) && (rh))
		{
			if ((client_x >= rx) && (client_y >= ry) && (client_x < rx + rw) && (client_y < ry + rh))
			{
				out_pixel_pt->x = ((client_x - rx) * (__int64)_viv_image_wide) / rw;
				out_pixel_pt->y = ((client_y - ry) * (__int64)_viv_image_high) / rh;
				
				return TRUE;
			}
		}
	}
	
	return FALSE;
}

// get the source pixel color from the specified position.
// doesn't use mipmaps.
static void _viv_get_src_pixel_rgb(int src_x,int src_y,COLORREF *out_colorref)
{
	RECT client_rect;
	int wide;
	int high;
	int rx;
	int ry;
	int rw;
	int rh;
	
	_viv_viewport_rect(&client_rect);
	wide = client_rect.right - client_rect.left;
	high = client_rect.bottom - client_rect.top;

	if (_viv_frame_count)
	{
		HDC screen_hdc;
		
		screen_hdc = GetDC(0);
		
		if (screen_hdc)
		{
			HDC mem_hdc;
			
			_viv_get_render_size(&rw,&rh);

			rw = (int)(rw * _viv_dst_zoom_values[_viv_dst_zoom_x_pos]);
			rh = (int)(rh * _viv_dst_zoom_values[_viv_dst_zoom_y_pos]);

			rx = (((_viv_dst_pos_x - 250) * (wide*2)) / 1000) - (rw / 2) - _viv_view_x;
			ry = (((_viv_dst_pos_y - 250) * (high*2)) / 1000) - (rh / 2) - _viv_view_y;
			
			mem_hdc = CreateCompatibleDC(screen_hdc);
			if (mem_hdc)
			{
				HGDIOBJ last_hbitmap;
				
				last_hbitmap = SelectObject(mem_hdc,_viv_frames[_viv_frame_position].hbitmap);
				
				if (last_hbitmap)
				{
					*out_colorref = GetPixel(mem_hdc,src_x,src_y);
					
					SelectObject(mem_hdc,last_hbitmap);
				}
				
				DeleteDC(mem_hdc);
			}
			
			ReleaseDC(0,screen_hdc);
		}
	}
}

static int _viv_clamp_zoom_pos(int zoom_pos)
{
	if (zoom_pos > _VIV_ZOOM_MAX-1)
	{
		return _VIV_ZOOM_MAX-1;
	}

	if (zoom_pos < 0)
	{
		return 0;
	}
	
	return zoom_pos;
}

// Show the preloaded image. Returns FALSE when the preload cannot be used and
// the caller must fall back to a normal load (the preload has been discarded).
static BOOL _viv_open_preload(void)
{
    /* A display-size prefetch rendered for a window size that no longer holds
       is stale: drop it instead of painting it as if it were exact. Check this
       before touching the running decode, so a stale prefetch costs nothing. */
    if (_viv_preload_preview.hbitmap && _viv_preload_preview.display &&
        !_viv_preview_matches_fit(&_viv_preload_preview))
    {
        _viv_clear_preload();
        _viv_load_is_preload = 0;
        return FALSE;
    }

    /* A decode of a different file must not publish its frame over the image we
       are about to show. Retire it: it keeps running at low priority and its
       replies are dropped. */
    if (_viv_active_load)
    {
        if (_viv_same_image(_viv_load_fd, _viv_preload_fd))
        {
            InterlockedExchange(&_viv_active_load->promoted, 1);
            if (_viv_active_load->thread)
                SetThreadPriority(_viv_active_load->thread, THREAD_PRIORITY_NORMAL);
        }
        else
        {
            if (_viv_retired_load) return FALSE;
            _viv_cancel_load(FALSE);
            if (_viv_active_load->thread)
                SetThreadPriority(_viv_active_load->thread, THREAD_PRIORITY_BELOW_NORMAL);
            _viv_retired_load = _viv_active_load;
            _viv_active_load = NULL;
        }
    }
	os_copy_memory(_viv_current_fd,_viv_preload_fd,sizeof(WIN32_FIND_DATA));

    if (!_viv_active_load && _viv_preload_preview.hbitmap && !_viv_preload_frames)
    {
        WIN32_FIND_DATA file = *_viv_preload_fd;
        _viv_load_is_preload = 0;
        _viv_show_preview(&_viv_preload_preview, &file);
        _viv_clear_preload();
        if (_viv_preview.defer_detail) _viv_preload_next();
        else _viv_open(&file, 0);
        return TRUE;
    }

	if (_viv_preload_state == 0)
	{
		// loading...
		// do we have the first frame?
        if (_viv_preload_preview.hbitmap)
        {
            _viv_load_is_preload = 0;
            _viv_should_activate_preload_on_load = 0;
            _viv_show_preview(&_viv_preload_preview, _viv_load_fd);
            _viv_clear_preload();
        }
        else
		if (_viv_preload_frame_loaded_count)
		{
			// save current image to last image.
			viv_copy_current_image_to_last_image();

			// switch now..
			_viv_load_is_preload = 0;
			_viv_activate_preload();
			_viv_status_update();
		}
		else
		{
			// still loading...
			// wait...
			if (!_viv_should_activate_preload_on_load)
			{
				_viv_should_activate_preload_on_load = 1;

				// show loading...
				_viv_status_update();
			}

			debug_printf("STILL LOADING...\n");
		}
	}
	else
	if (_viv_preload_state == 1)
	{
		// loaded
		if (!_viv_preload_frames && !_viv_preload_preview.hbitmap)
		{
			// Nothing was actually produced (cancelled/failed between replies):
			// fall back to a normal load instead of showing an empty frame.
			_viv_load_is_preload = 0;
			return FALSE;
		}

		// save current image to last image.
		viv_copy_current_image_to_last_image();

		// loaded
		// preload next below..
		_viv_load_is_preload = 0;
		_viv_status_update();

		_viv_activate_preload();

		_viv_preload_next();
	}
	else
	{
		// save current image to last image.
		viv_copy_current_image_to_last_image();

		// failed.
		// preload next below..
		_viv_load_failed = 1;
		_viv_load_is_preload = 0;
		_viv_status_update();

		_viv_clear();

		_viv_start_first_frame();

		_viv_process_pending_clear();

		_viv_preload_next();
	}
    return TRUE;
}

/*
static void _viv_get_tooltip(void)
{
	if (_viv_tooltip_hwnd)
	{
		return;
	}
	
	_viv_tooltip_hwnd = CreateWindowExA(
		WS_EX_TOPMOST|WS_EX_NOACTIVATE,
		(const utf8_t *)TOOLTIPS_CLASSA,
		(const utf8_t *)"",
		WS_POPUP | TTS_ALWAYSTIP | TTS_NOPREFIX | TTS_NOANIMATE | WS_GROUP,
		0,0,0,0,
		0,0,os_hinstance,0);
		
	SendMessage(_viv_tooltip_hwnd,TTM_SETDELAYTIME,TTDT_INITIAL,MAKELONG(0,0));
}

static void _viv_tooltip_hide(void)
{
	if (_viv_tooltip_hwnd)
	{
		DestroyWindow(_viv_tooltip_hwnd);
		
		_viv_tooltip_hwnd = 0;
	}
}

static void _viv_tooltip_update(void)
{	
	wchar_t pixel_info_buf[STRING_SIZE];

	_viv_get_tooltip();
	
	string_printf(pixel_info_buf,"%d,%d: %d,%d,%d",_viv_src_pixel_x,_viv_src_pixel_y,_viv_src_pixel_r,_viv_src_pixel_g,_viv_src_pixel_b);

	if (_viv_tooltip_hwnd)
	{
		TOOLINFO ti;
		DWORD message_id;
		
		os_zero_memory(&ti,sizeof(TOOLINFO));
		ti.cbSize = sizeof(TOOLINFO);
		ti.uFlags = TTF_SUBCLASS | TTF_TRANSPARENT | TTF_IDISHWND;
		ti.hwnd = _viv_hwnd;
		ti.uId = (UINT_PTR)_viv_hwnd;
		
		if (SendMessage(_viv_tooltip_hwnd,TTM_GETTOOLINFO,0,(LPARAM)&ti))
		{
			message_id = TTM_UPDATETIPTEXTW;
		}
		else
		{
			message_id = TTM_ADDTOOLW;
		}

		os_zero_memory(&ti,sizeof(TOOLINFO));
		ti.cbSize = sizeof(TOOLINFO);
		ti.uFlags = TTF_SUBCLASS | TTF_TRANSPARENT | TTF_IDISHWND;
		ti.hwnd = _viv_hwnd;
		ti.uId = (UINT_PTR)_viv_hwnd;
		ti.lpszText = pixel_info_buf;

		SendMessage(_viv_tooltip_hwnd,message_id,0,(LPARAM)&ti);
		SendMessage(_viv_tooltip_hwnd,TTM_TRACKACTIVATE,TRUE,(LPARAM)&ti);
		
		_viv_tooltip_update_track_position();
	}
}

static void _viv_tooltip_update_track_position(void)
{
	if (_viv_tooltip_hwnd)
	{
		POINT cursor_point;

		GetCursorPos(&cursor_point);
		
		SendMessage(_viv_tooltip_hwnd,TTM_TRACKPOSITION,0,(LPARAM)MAKELONG(cursor_point.x,cursor_point.y));
	}
}
*/
