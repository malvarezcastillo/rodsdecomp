local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.PopPos = {}
MapInfo.PopEnmInfo = {}
MapInfo.PopAreaInfo = {}
MapInfo.Camera.X0 = 2.9
MapInfo.Camera.Z0 = -1000
MapInfo.Camera.X1 = 6.8
MapInfo.Camera.Z1 = 7.4
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = 4.03,
  Y = 0,
  Z = 7.44,
  Radius = 0.4,
  Action = 1,
  MapType = 19,
  MapNo = 2,
  PosNo = 0
}
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 1,
  X0 = 6.85,
  Y0 = -2,
  Z0 = -5,
  X1 = 7.05,
  Y1 = 2,
  Z1 = -1,
  Action = 0,
  MapType = 19,
  MapNo = 4,
  PosNo = -1
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 0.0037,
  Y = 0.03,
  Z = -6.545
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 8,
  Y = 0,
  Z = -7.9
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = 5,
  Y = 1,
  Z = 5
}
local1 = local1 + 1
MapInfo.Pos[local1] = {
  X = -3.8000000000000003,
  Y = 0.0078,
  Z = 10.4
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(136) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 58,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/event/tre1903.lbn",
    X = 4.019043,
    Y = 0.0286,
    Z = -6.96606
  }
end
MapInfo.FixNpcInfoNum = local1
local1 = 1
MapInfo.PopPos[local1] = {
  X = 4.03,
  Y = 0.0286,
  Z = 5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.03,
  Y = 0.0286,
  Z = 3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.03,
  Y = 0.0286,
  Z = 1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 4.03,
  Y = 0.0286,
  Z = -1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.6577,
  Y = 0.0286,
  Z = -5
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.6577,
  Y = 0.0286,
  Z = -3
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.6577,
  Y = 0.0286,
  Z = -1
}
local1 = local1 + 1
MapInfo.PopPos[local1] = {
  X = 5.6577,
  Y = 0.0286,
  Z = 1
}
MapInfo.PopPosNum = local1
local1 = 1
MapInfo.PopEnmInfo[local1] = {ID = 21}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 31}
local1 = local1 + 1
MapInfo.PopEnmInfo[local1] = {ID = 9}
MapInfo.PopEnmNum = local1
MapInfo.PopNum = 3
MapInfo.PopTime = 10
SetFieldBgmNo(4)
