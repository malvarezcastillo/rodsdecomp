local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 5
MapInfo.Camera.Z0 = -17.5
MapInfo.Camera.X1 = 11.15
MapInfo.Camera.Z1 = 6
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 11.2,
  Y0 = -2,
  Z0 = -17,
  X1 = 11.4,
  Y1 = 2,
  Z1 = -6,
  Action = 0,
  MapType = 8,
  MapNo = 6,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 7,
  Y = 0.2,
  Z = -8
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 3,
  Y = 1,
  Z = 3
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(116) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre0807.lbn",
    X = 6.3423,
    Y = 0.0078,
    Z = -7.7148
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 8.1636,
  Y = 0.0078,
  Z = -16.2214
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 9.2749,
  Y = 0.0078,
  Z = -15.5012
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.2429,
  Y = 0.0078,
  Z = -13.5654
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 8.7969,
  Y = 0.0078,
  Z = -7.604
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 27}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 28}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 34}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 30}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 2
MapInfo.PopTime = 15
SetFieldBgmNo(5)
