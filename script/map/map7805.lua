local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = -5.2
MapInfo.Camera.Z0 = -6.2
MapInfo.Camera.X1 = 5.2
MapInfo.Camera.Z1 = 4.2
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5.2,
  Y0 = 0,
  Z0 = -6,
  X1 = -5.4,
  Y1 = 2,
  Z1 = 4,
  Action = 0,
  MapType = 78,
  MapNo = 4,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = -5,
  Y0 = 0,
  Z0 = 4.2,
  X1 = 5,
  Y1 = 2,
  Z1 = 4.4,
  Action = 0,
  MapType = 78,
  MapNo = 8,
  PosNo = -1
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 5.2,
  Y0 = 0,
  Z0 = -6,
  X1 = 5.4,
  Y1 = 2,
  Z1 = 4,
  Action = 0,
  MapType = 78,
  MapNo = 6,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 10,
  Y = 0.5,
  Z = 9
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
if CheckGameFlag(148) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre7805.lbn",
    X = 0.6431,
    Y = 0.0078,
    Z = -5.3232
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = -2,
  Y = 0.0078,
  Z = -3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2,
  Y = 0.0078,
  Z = -3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2,
  Y = 0.0078,
  Z = 0
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2,
  Y = 0.0078,
  Z = 0
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = -2,
  Y = 0.0078,
  Z = 2
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 2,
  Y = 0.0078,
  Z = 2
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 56}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 61}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 6
MapInfo.PopTime = 3
SetFieldBgmNo(5)
