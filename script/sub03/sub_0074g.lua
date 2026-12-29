local local1 = {}
local local2, local3, local4
if CheckGameFlag(1544) == true and CheckGameFlag(1548) == false then
  local2 = -8.897461
  local3 = 0.0078
  local4 = -8.61792
  local1.PECO_ICHI = LoadUnit(19, 96)
  SetUnitPos(local1.PECO_ICHI, local2, local3, local4)
  SetUnitScriptFile(local1.PECO_ICHI, "/script/sub03/sub_0074h.lbn")
end
if CheckGameFlag(1545) == true and CheckGameFlag(1549) == false then
  local2 = -4.208008
  local3 = 0.0078
  local4 = 2.526611
  local1.PECO_NI = LoadUnit(19, 96)
  SetUnitPos(local1.PECO_NI, local2, local3, local4)
  SetUnitScriptFile(local1.PECO_NI, "/script/sub03/sub_0074h.lbn")
end
if CheckGameFlag(1546) == true and CheckGameFlag(1550) == false then
  local2 = 9.2146
  local3 = 0.0078
  local4 = 3.112549
  local1.PECO_SAN = LoadUnit(19, 96)
  SetUnitPos(local1.PECO_SAN, local2, local3, local4)
  SetUnitScriptFile(local1.PECO_SAN, "/script/sub03/sub_0074h.lbn")
end
if CheckGameFlag(1547) == true and CheckGameFlag(1551) == false then
  local2 = -4.321289
  local3 = 0.0078
  local4 = 8.265381
  local1.PECO_YON = LoadUnit(19, 96)
  SetUnitPos(local1.PECO_YON, local2, local3, local4)
  SetUnitScriptFile(local1.PECO_YON, "/script/sub03/sub_0074h.lbn")
end
Fadein(true, true, 60)
WaitFade()
