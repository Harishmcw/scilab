/*
 * Scilab ( https://www.scilab.org/ ) - This file is part of Scilab
 * Copyright (C) 2024 - Dassault Systèmes - Bruno JOFRET
 * For more information, see the COPYING file which you should have received
 * along with this program.
*/
package org.scilab.modules.types;

import java.io.IOException;
import java.io.ObjectInput;
import java.io.ObjectOutput;
import java.util.HashMap;
import java.util.Set;

public class ScilabStruct implements ScilabType {

	protected String varName;
	transient protected boolean byref;
	protected HashMap<String, ScilabType> data;
	
	public ScilabStruct() {
		this.data = new HashMap<String, ScilabType>();
	}
	
	public ScilabStruct(String varName) {
		this.varName = varName;
		this.data = new HashMap<String, ScilabType>();
	}
	
	@Override
	public void writeExternal(ObjectOutput out) throws IOException {
		// TODO Auto-generated method stub
		
	}

	@Override
	public void readExternal(ObjectInput in) throws IOException, ClassNotFoundException {
		// TODO Auto-generated method stub
		
	}

	@Override
	public ScilabTypeEnum getType() {
		return ScilabTypeEnum.sci_struct;
	}

	@Override
	public boolean isReference() {
		return byref;
	}

	@Override
	public int getWidth() {
		// TODO Auto-generated method stub
		return 0;
	}

	@Override
	public int getHeight() {
		// TODO Auto-generated method stub
		return 0;
	}

	@Override
	public boolean isEmpty() {
		return data.isEmpty();
	}

	@Override
	public String getVarName() {
		// TODO Auto-generated method stub
		return null;
	}

	@Override
	public boolean isSwaped() {
		return false;
	}

	@Override
	public Object getSerializedObject() {
		// TODO Auto-generated method stub
		return null;
	}

	public Set<String> getFieldNames() {
		return data.keySet();
	}
	public void setField(String fieldName, ScilabType fieldValue) {
		data.put(fieldName, fieldValue);
	}
	
	public ScilabType getField(String fieldName) {
		return data.get(fieldName);
	}
	
	@Override
	public String toString() {
		if (isEmpty()) {
			return "[struct] with no field";
		}
		
		StringBuilder result = new StringBuilder();
		Set<String> keySet = data.keySet();
		result.append("[struct] with fields:\n");
		
		keySet.forEach(key -> result.append("  " + key + " = " + data.get(key).toString() + "\n"));
		
		return result.toString();
	}
}
