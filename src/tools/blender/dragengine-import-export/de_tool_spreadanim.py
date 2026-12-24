# -*- coding: utf-8 -*-
#
# Drag[en]gine Blender Scripts
#
# Copyright (C) 2022, Plüss Roland (roland@rptd.ch)
# 
# This program is free software; you can redistribute it and/or 
# modify it under the terms of the GNU General Public License 
# as published by the Free Software Foundation; either 
# version 2 of the License, or (at your option) any later 
# version.
#
# This program is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
# GNU General Public License for more details.
# 
# You should have received a copy of the GNU General Public License
# along with this program; if not, write to the Free Software
# Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.
#
# NOTE: For the GPL copy see http://www.gnu.org/licenses/gpl.html
#

import bpy
import re

from .de_porting import registerClass, appendToMenu
from .de_helpers import ActionSlotHelper


# Tool Spread Animation
#########################

bpy.types.Scene.dragengine_spreadanimtarget = bpy.props.StringProperty(
	name="Target", description="Target Action (Reg-Ex)", default="move\..+")

class OBJECT_OT_DEToolSpreadAnimation(bpy.types.Operator):
	bl_idname = "dragengine.spreadanim"
	bl_label = "Spread animation"
	bl_icon = 'KEYFRAME'
	bl_options = {'REGISTER', 'UNDO'}
	__doc__ = """Copy animation data of selected bones to all actions matching target regular expression"""
	
	@classmethod
	def poll(cls, context):
		if not context.selected_pose_bones:
			return False
		
		o = context.active_object
		if not o or not o.pose:
			return False
		
		ad = o.animation_data
		if not ad or not ad.action:
			return False
		
		return True
	
	def execute(self, context):
		object = context.active_object
		if not object:
			return {'FINISHED'}
		
		pose = object.pose
		if not pose:
			return {'FINISHED'}
		
		action = object.animation_data.action
		if not action:
			return {'FINISHED'}
		
		selectedBones = context.selected_pose_bones
		if not selectedBones:
			return {'FINISHED'}
		
		ash = ActionSlotHelper(object)
		agroups = ash.groups(action)
		
		reTarget = re.compile(context.scene.dragengine_spreadanimtarget)
		targets = [x for x in bpy.data.actions
			 if not x == action and reTarget.match(x.name)]
		
		for bone in selectedBones:
			if not bone.name in agroups:
				continue
			group = agroups[bone.name]
			#print('spread animation for bone: {}'.format(bone.name))
			
			# remove first all fcurves in all targets linked to bone name
			for target in targets:
				tgroups = ash.groups(target)
				if bone.name in tgroups:
					tgroup = tgroups[bone.name]
					delgroups = [x for x in ash.fcurves(target) if x.group == tgroup]
					for delgroup in delgroups:
						ash.fcurves(target).remove(delgroup)
			
			# create copy of all fcurves in all targets
			fcurves = [x for x in ash.fcurves(action) if x.group == group]
			
			for target in targets:
				#print('- copy to action: {}'.format(target.name))
				
				for fcurve in fcurves:
					tfcurve = ash.fcurves(target).new(fcurve.data_path, index=fcurve.array_index)
					tfcurve.group = ash.ensure_group(target, bone.name)
					
					tfcurve.auto_smoothing = fcurve.auto_smoothing
					tfcurve.color = fcurve.color
					tfcurve.color_mode = fcurve.color_mode
					tfcurve.extrapolation = fcurve.extrapolation
					tfcurve.hide = fcurve.hide
					tfcurve.mute = fcurve.mute
					tfcurve.lock = fcurve.lock
					
					tfcurve.keyframe_points.add(len(fcurve.keyframe_points))
					
					for i in range(len(fcurve.keyframe_points)):
						kfp = fcurve.keyframe_points[i]
						tkfp = tfcurve.keyframe_points[i]
						
						tkfp.co = kfp.co
						tkfp.handle_left = kfp.handle_left
						tkfp.handle_right = kfp.handle_right
						tkfp.handle_left_type = kfp.handle_left_type
						tkfp.handle_right_type = kfp.handle_right_type
						tkfp.interpolation = kfp.interpolation
					
					tfcurve.update()
		
		return {'FINISHED'}

registerClass(OBJECT_OT_DEToolSpreadAnimation)
appendToMenu(bpy.types.VIEW3D_MT_pose, OBJECT_OT_DEToolSpreadAnimation)
