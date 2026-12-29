local local1 = 0
MapInfo = {}
MapInfo.Camera = {}
MapInfo.Area = {}
MapInfo.Pos = {}
MapInfo.FixNpcInfo = {}
MapInfo.Camera.X0 = -15
MapInfo.Camera.Z0 = -15
MapInfo.Camera.X1 = 15
MapInfo.Camera.Z1 = 15
local1 = local1 + 1
MapInfo.Area[local1] = {
  Type = 0,
  X = -0.572,
  Y = 0,
  Z = 1.2446,
  Radius = 0.2,
  Action = 1,
  MapType = 45,
  MapNo = 0,
  PosNo = 0
}
MapInfo.AreaNum = local1
local1 = 1
MapInfo.Pos[local1] = {
  X = 1.3849,
  Y = 0.0078,
  Z = 0.02200000000000002
}
MapInfo.PosNum = local1
local1 = 0
if CheckGameFlag(697) == false then
  local1 = local1 + 1
  MapInfo.FixNpcInfo[local1] = {
    ID = 53,
    Size = 2,
    Attr = 2,
    ScriptName = "/script/sub04/sub_0108a.lbn",
    X = -0.22,
    Y = 0.0078,
    Z = -0.6,
    Rot = 1
  }
end
MapInfo.FixNpcInfoNum = local1
SetFieldBgmNo(2)
